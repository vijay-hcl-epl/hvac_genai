/**
 * @file    command_handler.c
 * @brief   Command Handler Unit – implementation.
 *
 * Receives single-byte ASCII commands ('0'-'5') via USART2 interrupt.
 * Validates against the configured command range and stores the result.
 * Invalid commands are silently discarded (no ACK / NAK).
 *
 * Traceability: SWE-REQ-001, SWE-REQ-006, SWE-REQ-017, SWE-REQ-027,
 *               SWE-REQ-028, SWE-REQ-032, SWE-REQ-049
 * LLD Reference: SW-LLD-Command Handler Unit
 */

#include "command_handler.h"
#include "config_calibration.h"
#include "main.h"

/* BSP handle – defined in main.c */
extern UART_HandleTypeDef huart2;

/* ---------------------------------------------------------------------------
 * Module-level state
 * -------------------------------------------------------------------------*/
static uint8_t  s_rx_byte       = 0U;        /**< Single-byte DMA/IT buffer. */
static uint8_t  s_target_pos    = 0U;        /**< Last validated target.     */
static volatile bool s_new_cmd  = false;     /**< Flag: new cmd available.   */

/* ---------------------------------------------------------------------------
 * Public API
 * -------------------------------------------------------------------------*/

void CmdHandler_Init(void)
{
    s_new_cmd = false;
    /* Start non-blocking UART receive for 1 byte. */
    (void)HAL_UART_Receive_IT(&huart2, &s_rx_byte, UART_RX_BUF_SIZE);
}

bool CmdHandler_Poll(uint8_t *p_target_pos)
{
    if ((p_target_pos == NULL) || (!s_new_cmd))
    {
        return false;
    }

    *p_target_pos = s_target_pos;
    s_new_cmd     = false;
    return true;
}

/**
 * @brief  Called from HAL_UART_RxCpltCallback (defined in hvac_app.c).
 *         Validates the received byte and re-arms reception.
 */
void CmdHandler_RxCallback(void)
{
    /* Convert ASCII to numeric position. */
    uint8_t cmd_val;

    if ((s_rx_byte >= CMD_ASCII_OFFSET) &&
        (s_rx_byte <= (CMD_ASCII_OFFSET + CMD_MAX_POSITION)))
    {
        cmd_val = s_rx_byte - (uint8_t)CMD_ASCII_OFFSET;

        if (cmd_val <= CMD_MAX_POSITION)
        {
            s_target_pos = cmd_val;
            s_new_cmd    = true;
        }
        /* else: out of range – silently discard. */
    }
    /* else: non-numeric or out-of-range byte – silently discard. */

    /* Re-arm UART reception for the next byte. */
    (void)HAL_UART_Receive_IT(&huart2, &s_rx_byte, UART_RX_BUF_SIZE);
}
