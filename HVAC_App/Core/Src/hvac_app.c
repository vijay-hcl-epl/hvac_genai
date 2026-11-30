/**
 * @file    hvac_app.c
 * @brief   HVAC Application Integration Unit – implementation.
 *
 * Coordinates initialisation and periodic execution of all software units.
 * Also provides the HAL UART Rx callback to route to the command handler.
 *
 * Traceability: All SWE-REQ-001 through SWE-REQ-050.
 * Architecture Reference: SW-ARCH-001 (Component-based Architecture).
 * LLD Reference: All 6 SW-LLD units.
 */

#include "hvac_app.h"
#include "config_calibration.h"
#include "position_sensing.h"
#include "command_handler.h"
#include "motor_control.h"
#include "led_indication.h"
#include "error_handling.h"
#include "main.h"

/* BSP handle – defined in main.c */
extern UART_HandleTypeDef huart2;

/* ---------------------------------------------------------------------------
 * Public API
 * -------------------------------------------------------------------------*/

void hvac_app_init(void)
{
    /*
     * Initialisation order:
     *  1. Position Sensing   – reads initial ADC / position.
     *  2. Motor Control      – ensures motor OFF, starts PWM timer.
     *  3. LED Indication     – turns on status LED, sets position LEDs.
     *  4. Error Handling     – clears error state.
     *  5. Command Handler    – arms UART reception.
     */
    PosSense_Init();
    Motor_Init();
    Led_Init();
    ErrHandler_Init();
    CmdHandler_Init();
}

void hvac_app_task(void)
{
    uint8_t new_target = 0U;

    /* 1. Read current flap position from potentiometer. */
    PosSense_Update();

    /* 2. Check for errors (ADC out of range → stop motor). */
    ErrHandler_Update();

    /* 3. If no error, process commands and drive motor. */
    if (!ErrHandler_IsAdcError())
    {
        /* 3a. Check for a new UART command. */
        if (CmdHandler_Poll(&new_target))
        {
            Motor_SetTarget(new_target);
        }

        /* 3b. Run motor control cycle. */
        Motor_Update();
    }

    /* 4. Update position LEDs. */
    Led_UpdatePosition(PosSense_GetCurrentPosition());
}

/* ---------------------------------------------------------------------------
 * HAL Callback – UART Rx Complete
 *
 * This weak-override routes to the command handler.
 * It is NOT placed in main.c to keep application logic separate.
 * -------------------------------------------------------------------------*/
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART2)
    {
        CmdHandler_RxCallback();
    }
}
