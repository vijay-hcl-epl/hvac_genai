/**
 * @file    app_layer.h
 * @brief   Application Layer for HVAC Flap Actuator
 *
 * Handles UART command reception, validation, LED feedback,
 * and test/diagnostic interfaces.
 *
 * Traceability: SWE-REQ-001, SWE-REQ-002, SWE-REQ-004, SWE-REQ-011,
 *               SWE-REQ-012, SWE-REQ-014, SWE-REQ-015, SWE-REQ-017,
 *               SWE-REQ-018, SWE-REQ-020, SWE-REQ-023
 * LLD Reference: SW-LLD-Application Layer
 */

#ifndef APP_LAYER_H
#define APP_LAYER_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/* ---------------------------------------------------------------------------
 * Public API
 * -----------------------------------------------------------------------*/

/**
 * @brief  Initialise the application layer.
 *
 * Reads the initial flap position, turns on the power LED,
 * and sets the position LED for the detected position.
 */
void App_Init(void);

/**
 * @brief  Periodic application processing – call from the super-loop.
 *
 * Checks for UART commands, validates them, forwards valid
 * commands to the control layer, and updates LED indicators.
 */
void App_Task(void);

#ifdef __cplusplus
}
#endif

#endif /* APP_LAYER_H */
