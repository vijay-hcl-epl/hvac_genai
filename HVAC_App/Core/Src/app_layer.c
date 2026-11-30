/**
 * @file    app_layer.c
 * @brief   Application Layer – implementation
 *
 * Traceability: SWE-REQ-001, SWE-REQ-002, SWE-REQ-004, SWE-REQ-011,
 *               SWE-REQ-012, SWE-REQ-014, SWE-REQ-015, SWE-REQ-017,
 *               SWE-REQ-018, SWE-REQ-020, SWE-REQ-023
 * LLD Reference: SW-LLD-Application Layer
 */

#include "app_layer.h"
#include "control_layer.h"
#include "hal_layer.h"

/* ---------------------------------------------------------------------------
 * Valid command range
 * -----------------------------------------------------------------------*/

/** ASCII '0' .. '5' map to positions 0..5 (SWE-REQ-001). */
#define CMD_MIN_CHAR  ('0')
#define CMD_MAX_CHAR  ('5')

/* ---------------------------------------------------------------------------
 * Internal state
 * -----------------------------------------------------------------------*/
static uint8_t lastDisplayedPosition = CTRL_POSITION_INVALID;

/* ---------------------------------------------------------------------------
 * Internal helpers
 * -----------------------------------------------------------------------*/

/**
 * @brief  Validate a received byte as a flap-position command.
 * @param  byte  Received character.
 * @return Position index [0..5] or CTRL_POSITION_INVALID.
 */
static uint8_t ValidateCommand(uint8_t byte)
{
    if ((byte >= (uint8_t)CMD_MIN_CHAR) && (byte <= (uint8_t)CMD_MAX_CHAR))
    {
        return byte - (uint8_t)CMD_MIN_CHAR;
    }
    return CTRL_POSITION_INVALID;  /* Invalid – will be discarded */
}

/**
 * @brief  Update position LEDs if the displayed position has changed.
 *
 * Ensures at most one green LED is ON (SWE-REQ-017).
 */
static void UpdatePositionLED(void)
{
    uint8_t pos = Control_GetCurrentPosition();

    if (pos != lastDisplayedPosition)
    {
        if (pos < HAL_FLAP_POSITION_COUNT)
        {
            HAL_Layer_LED_SetPosition(pos);
        }
        else
        {
            HAL_Layer_LED_AllPositionOff();
        }
        lastDisplayedPosition = pos;
    }
}

/* ========================================================================= */
/*  Public API                                                               */
/* ========================================================================= */

void App_Init(void)
{
    /* Turn on power / status LED (SWE-REQ-018) */
    HAL_Layer_LED_SetPower(1U);

    /* Show initial position on LEDs (SWE-REQ-011, SWE-REQ-023) */
    uint8_t initPos = Control_GetCurrentPosition();
    if (initPos < HAL_FLAP_POSITION_COUNT)
    {
        HAL_Layer_LED_SetPosition(initPos);
        lastDisplayedPosition = initPos;
    }
    else
    {
        HAL_Layer_LED_AllPositionOff();
        lastDisplayedPosition = CTRL_POSITION_INVALID;
    }

    /* Send startup message via UART (SWE-REQ-004 test interface) */
    HAL_Layer_UART_Transmit("HVAC Flap Actuator Ready\r\n");
}

void App_Task(void)
{
    /* --- 1.  Process UART commands (SWE-REQ-014, SWE-REQ-015, SWE-REQ-020) --- */
    if (HAL_Layer_UART_IsRxReady() != 0U)
    {
        uint8_t rxByte  = HAL_Layer_UART_GetByte();
        uint8_t cmdPos  = ValidateCommand(rxByte);

        if (cmdPos != CTRL_POSITION_INVALID)
        {
            /* Valid command – forward to control layer (SWE-REQ-001, SWE-REQ-005) */
            CtrlStatus_t st = Control_MoveToPosition(cmdPos);

            if (st == CTRL_STATUS_OK)
            {
                /* Acknowledge valid command (SWE-REQ-004 test interface) */
                HAL_Layer_UART_Transmit("CMD OK: Moving to position \0");
                char posChar[4];
                posChar[0] = (char)('0' + cmdPos);
                posChar[1] = '\r';
                posChar[2] = '\n';
                posChar[3] = '\0';
                HAL_Layer_UART_Transmit(posChar);
            }
            else
            {
                HAL_Layer_UART_Transmit("CMD ERR: ADC error\r\n");
            }
        }
        else
        {
            /* Invalid command – discard silently (SWE-REQ-002) */
        }

        /* Restart UART reception for next byte */
        HAL_Layer_UART_StartReceive();
    }

    /* --- 2.  Update position LEDs (SWE-REQ-017, SWE-REQ-023) --- */
    UpdatePositionLED();
}
