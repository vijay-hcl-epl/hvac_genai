/**
 * @file    hvac_app.c
 * @brief   HVAC Application – top-level init and super-loop task
 *
 * Coordinates all application modules according to the layered architecture.
 * This file does NOT contain algorithms; those reside in their own modules.
 *
 * Modules initialised and coordinated:
 *   - Input Handler   (UART command reception)
 *   - Position Sensing (ADC sampling & mapping)
 *   - Motor Control   (DC motor actuation)
 *   - LED Control     (status & position indication)
 *   - App Logic       (command interpretation & state management)
 */

#include "hvac_app.h"
#include "input_handler.h"
#include "position_sensing.h"
#include "motor_control.h"
#include "led_control.h"
#include "app_logic.h"
#include "main.h"

/* ---------------------------------------------------------------------------
 * External peripheral handle (defined in main.c) – used for UART callback
 * --------------------------------------------------------------------------- */
extern UART_HandleTypeDef huart2;

/* ---------------------------------------------------------------------------
 * Public API
 * --------------------------------------------------------------------------- */

void hvac_app_init(void)
{
    /*
     * Initialisation order follows the layered architecture:
     *   1. HAL peripherals already initialised by MX_ functions in main().
     *   2. Motor Control — ensure safe state first.
     *   3. Position Sensing — read initial position.
     *   4. LED Control — power LED on, initial position LED.
     *   5. Input Handler — start UART reception.
     *   6. App Logic — coordinate initial state.
     */
    MotorControl_Init();
    PositionSensing_Init();
    LedControl_Init();
    InputHandler_Init();
    AppLogic_Init();
}

void hvac_app_task(void)
{
    /*
     * One processing cycle:
     *   1. Process any pending UART input.
     *   2. Run application logic (samples ADC, controls motor & LEDs).
     */
    InputHandler_Process();
    AppLogic_Process();
}

/* ---------------------------------------------------------------------------
 * HAL UART Rx Complete Callback
 *
 * This weak callback is defined by the HAL and overridden here to route
 * USART2 events to the Input Handler module.
 * --------------------------------------------------------------------------- */
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART2)
    {
        InputHandler_RxCallback();
    }
}
