/**
 * @file control_logic.h
 * @brief Control Logic software unit - header
 *
 * Processes validated commands, determines target flap position,
 * sequences actuator actions.
 *
 * Traceability:
 *   SWE-REQ-002 (TX_aIH5oOo5EfG9GrPeukoMzQ)
 *   SWE-REQ-003 (TX_aFbyAOo5EfG9GrPeukoMzQ)
 *   SWE-REQ-007 (TX_aMs3oOo5EfG9GrPeukoMzQ)
 *   SWE-REQ-009 (TX_aM5E4Oo5EfG9GrPeukoMzQ)
 * Architecture: Control Logic
 * LLD: SW-LLD-Control Logic (TX_HDauEOpDEfG9GrPeukoMzQ)
 */

#ifndef CONTROL_LOGIC_H
#define CONTROL_LOGIC_H

#include <stdint.h>
#include <stdbool.h>

/** Return codes for control logic operations. */
typedef enum
{
    CTRL_OK              = 0U,  /**< Operation completed successfully.       */
    CTRL_ERR_NOT_INIT    = 1U,  /**< System not yet initialised.             */
    CTRL_ERR_INVALID_POS = 2U   /**< Requested position not allowed.         */
} ControlLogic_Status_t;

/**
 * @brief Initialise the Control Logic module.
 *
 * Marks the system as initialised and ensures motor output remains off
 * until initialisation is complete (SWE-REQ-009).
 */
void ControlLogic_Init(void);

/**
 * @brief Execute one control cycle.
 *
 * Checks for a pending command from Input Handler, reads sensor data,
 * sequences actuator actions, and updates status indicator.
 */
void ControlLogic_Run(void);

/**
 * @brief Query whether the system initialisation is complete.
 *
 * @return true if initialised, false otherwise.
 */
bool ControlLogic_IsInitialised(void);

#endif /* CONTROL_LOGIC_H */
