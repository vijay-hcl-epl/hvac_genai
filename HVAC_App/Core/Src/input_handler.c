/**
 * @file    input_handler.c
 * @brief   Input Handler Unit implementation
 *
 * SWE Traceability: SWE-REQ-001, SWE-REQ-002, SWE-REQ-003,
 *                   SWE-REQ-008, SWE-REQ-009, SWE-REQ-022, SWE-REQ-024
 * LLD Reference:    SW-LLD-Input Handler Unit
 */

#include "input_handler.h"
#include "main.h"
#include <string.h>

/* ---------------------------------------------------------------------------
 * External peripheral handle (defined in main.c)
 * --------------------------------------------------------------------------- */
extern UART_HandleTypeDef huart2;

/* ---------------------------------------------------------------------------
 * Module-level variables
 * --------------------------------------------------------------------------- */

/** Single-byte UART receive buffer */
static uint8_t s_rxByte;

/** Flag: a byte has been received via UART interrupt */
static volatile bool s_rxReady;

/** Flag: a valid, unconsumed command is available */
static bool s_commandAvailable;

/** Last validated target position */
static uint8_t s_targetPosition;

/* ---------------------------------------------------------------------------
 * Public API
 * --------------------------------------------------------------------------- */

void InputHandler_Init(void)
{
    s_rxReady          = false;
    s_commandAvailable = false;
    s_targetPosition   = 0U;

    /* Start reception of one byte in interrupt mode */
    (void)HAL_UART_Receive_IT(&huart2, &s_rxByte, INPUT_HANDLER_RX_BUF_SIZE);
}

void InputHandler_Process(void)
{
    if (s_rxReady)
    {
        s_rxReady = false;

        /*
         * Valid commands: ASCII '0' .. '5'
         * Anything else is silently ignored (SWE-REQ-008, SWE-REQ-022).
         */
        if ((s_rxByte >= (uint8_t)'0') &&
            (s_rxByte <= (uint8_t)('0' + INPUT_HANDLER_MAX_POSITION)))
        {
            s_targetPosition   = s_rxByte - (uint8_t)'0';
            s_commandAvailable = true;
        }
        /* else: invalid — silently ignored, no ACK/NACK */

        /* Re-arm UART reception for the next byte */
        (void)HAL_UART_Receive_IT(&huart2, &s_rxByte, INPUT_HANDLER_RX_BUF_SIZE);
    }
}

bool InputHandler_IsCommandAvailable(void)
{
    return s_commandAvailable;
}

uint8_t InputHandler_GetCommand(void)
{
    s_commandAvailable = false;
    return s_targetPosition;
}

/* ---------------------------------------------------------------------------
 * UART Rx complete callback
 * --------------------------------------------------------------------------- */

void InputHandler_RxCallback(void)
{
    s_rxReady = true;
}
