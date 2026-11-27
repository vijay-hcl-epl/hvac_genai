/**
 * @file input_handler.h
 * @brief Input Handler software unit - header
 *
 * Validates and accepts user commands received via UART.
 * Forwards valid commands to Control Logic; logs/ignores invalid ones.
 *
 * Traceability:
 *   SWE-REQ-001 (TX_aNKKoOo5EfG9GrPeukoMzQ)
 *   SWE-REQ-006 (TX_YRwN4Oo5EfG9GrPeukoMzQ)
 *   SWE-REQ-007 (TX_aMs3oOo5EfG9GrPeukoMzQ)
 *   SWE-REQ-010 (TX_aOQW0eo5EfG9GrPeukoMzQ)
 * Architecture: Input Handler
 * LLD: SW-LLD-Input Handler (TX_HDu3IOpDEfG9GrPeukoMzQ)
 */

#ifndef INPUT_HANDLER_H
#define INPUT_HANDLER_H

#include <stdint.h>
#include <stdbool.h>

/** Maximum number of discrete flap positions supported by configuration. */
#define INPUT_HANDLER_MAX_POSITIONS  8U

/** Return codes for input handler operations. */
typedef enum
{
    INPUT_OK            = 0U,  /**< Command accepted and forwarded.          */
    INPUT_ERR_INVALID   = 1U,  /**< Command failed validation.              */
    INPUT_ERR_TIMEOUT   = 2U   /**< Command not processed within time window.*/
} InputHandler_Status_t;

/**
 * @brief Initialise the Input Handler module.
 *
 * Loads the allowed discrete flap positions from configuration data
 * and prepares the command buffer.
 */
void InputHandler_Init(void);

/**
 * @brief Process a raw command byte received from UART.
 *
 * Validates the command against the configured allowed positions.
 * If valid, forwards the target position to Control Logic.
 * If invalid, logs the command and ignores it (SWE-REQ-006).
 *
 * @param[in] raw_command  Raw command byte from UART.
 * @return InputHandler_Status_t result of processing.
 */
InputHandler_Status_t InputHandler_ProcessCommand(uint8_t raw_command);

/**
 * @brief Check whether a pending command is available for Control Logic.
 *
 * @return true if a validated command is pending, false otherwise.
 */
bool InputHandler_IsCommandPending(void);

/**
 * @brief Retrieve the last validated target flap position.
 *
 * @return Target flap position index (valid only when IsCommandPending is true).
 */
uint8_t InputHandler_GetTargetPosition(void);

#endif /* INPUT_HANDLER_H */
