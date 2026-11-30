/**
 * @file    input_handler.h
 * @brief   Input Handler Unit – UART command reception, parsing, validation
 *
 * SWE Traceability: SWE-REQ-001, SWE-REQ-002, SWE-REQ-003,
 *                   SWE-REQ-008, SWE-REQ-009, SWE-REQ-022, SWE-REQ-024
 * LLD Reference:    SW-LLD-Input Handler Unit
 */

#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

/** Maximum number of supported flap positions (0..5) */
#define INPUT_HANDLER_MAX_POSITION  (5U)

/** Size of internal UART receive buffer */
#define INPUT_HANDLER_RX_BUF_SIZE   (1U)

/**
 * @brief  Initialise the Input Handler unit.
 *         Starts UART reception in interrupt mode.
 */
void InputHandler_Init(void);

/**
 * @brief  Periodic processing – checks for newly received UART data,
 *         parses and validates the command.
 *         Invalid commands are silently ignored.
 */
void InputHandler_Process(void);

/**
 * @brief  Returns whether a new, valid command is available.
 * @retval true  A valid command has been received and not yet consumed.
 * @retval false No new valid command.
 */
bool InputHandler_IsCommandAvailable(void);

/**
 * @brief  Returns the last valid target position and clears the flag.
 * @return Target flap position (0 .. INPUT_HANDLER_MAX_POSITION).
 *         Value is only meaningful when InputHandler_IsCommandAvailable()
 *         returned true immediately before this call.
 */
uint8_t InputHandler_GetCommand(void);

/**
 * @brief  UART Rx complete callback – to be called from
 *         HAL_UART_RxCpltCallback when huart == &huart2.
 */
void InputHandler_RxCallback(void);

#ifdef __cplusplus
}
#endif

#endif /* INPUT_HANDLER_H */
