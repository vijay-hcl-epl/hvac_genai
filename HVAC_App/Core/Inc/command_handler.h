/**
 * @file    command_handler.h
 * @brief   Command Handler Unit – UART command reception and validation.
 *
 * Traceability: SWE-REQ-001, SWE-REQ-006, SWE-REQ-017, SWE-REQ-027,
 *               SWE-REQ-028, SWE-REQ-032, SWE-REQ-049
 * LLD Reference: SW-LLD-Command Handler Unit
 */

#ifndef COMMAND_HANDLER_H
#define COMMAND_HANDLER_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief  Initialise the command handler (starts UART reception in IT mode).
 */
void CmdHandler_Init(void);

/**
 * @brief  Poll for a newly received valid command.
 *         Must be called periodically from the application task.
 * @param[out] p_target_pos  Pointer to store the validated target position.
 * @retval true   A new valid command is available; *p_target_pos is set.
 * @retval false  No new command; *p_target_pos is not modified.
 */
bool CmdHandler_Poll(uint8_t *p_target_pos);

/**
 * @brief  UART Rx complete callback – call from HAL_UART_RxCpltCallback.
 */
void CmdHandler_RxCallback(void);

#ifdef __cplusplus
}
#endif

#endif /* COMMAND_HANDLER_H */
