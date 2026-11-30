/*****************************************************************************
 * @file    application.h
 * @brief   Application Layer - Public Interface
 *
 * Handles user command interpretation, flap position management,
 * test interface, and system state reporting.
 *
 * Architecture Reference: Application Layer
 * SWE Traceability:
 *   SWE-REQ-001, SWE-REQ-013, SWE-REQ-016, SWE-REQ-017, SWE-REQ-025,
 *   SWE-REQ-027, SWE-REQ-033
 * LLD Reference: SW-LLD-Application Layer
 *****************************************************************************/
#ifndef APPLICATION_H
#define APPLICATION_H

#include <stdint.h>
#include <stdbool.h>

/*---------------------------------------------------------------------------
 * Constants
 *---------------------------------------------------------------------------*/

/** UART command representing '0'..'4' as ASCII for position 0..4
 *  (SWE-REQ-013, SWE-REQ-017) */
#define APP_CMD_POS_0   '0'
#define APP_CMD_POS_MAX '4'

/*---------------------------------------------------------------------------
 * Public API
 *---------------------------------------------------------------------------*/

/**
 * @brief Initialize the application layer.
 *        Initializes HAL and Control layers, sets up initial state.
 */
void APP_Init(void);

/**
 * @brief Main application processing function.
 *        Checks for incoming UART commands, validates, decodes,
 *        and forwards to Control Layer. Also calls CTRL_Update.
 *
 * SWE-REQ-001, SWE-REQ-007, SWE-REQ-009, SWE-REQ-013, SWE-REQ-017,
 * SWE-REQ-021, SWE-REQ-025, SWE-REQ-027, SWE-REQ-032, SWE-REQ-033
 */
void APP_Run(void);

/**
 * @brief Get current flap position for state reporting.
 * @return Current logical flap position.
 */
uint8_t APP_GetCurrentPosition(void);

/**
 * @brief Check if system is in error state.
 * @return true if error, false otherwise.
 */
bool APP_IsError(void);

#endif /* APPLICATION_H */
