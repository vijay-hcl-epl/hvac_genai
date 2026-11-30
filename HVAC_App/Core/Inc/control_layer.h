/**
 * @file    control_layer.h
 * @brief   Control Layer for HVAC Flap Actuator
 *
 * Manages flap movement, position monitoring, motor actuation,
 * ADC-to-position mapping, and error handling.
 *
 * Traceability: SWE-REQ-003, SWE-REQ-005, SWE-REQ-006, SWE-REQ-009,
 *               SWE-REQ-010, SWE-REQ-013, SWE-REQ-016, SWE-REQ-019,
 *               SWE-REQ-021, SWE-REQ-022
 * LLD Reference: SW-LLD-Control Layer
 */

#ifndef CONTROL_LAYER_H
#define CONTROL_LAYER_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/* ---------------------------------------------------------------------------
 * Constants
 * -----------------------------------------------------------------------*/

/** Total number of discrete flap positions. */
#define CTRL_NUM_POSITIONS       (6U)

/** Sentinel value for "no valid position". */
#define CTRL_POSITION_INVALID    (0xFFU)

/* ---------------------------------------------------------------------------
 * Error / status codes
 * -----------------------------------------------------------------------*/
typedef enum
{
    CTRL_STATUS_OK = 0U,       /**< Normal operation                  */
    CTRL_STATUS_MOVING,        /**< Motor currently moving             */
    CTRL_STATUS_ADC_ERROR,     /**< ADC value out of valid range       */
    CTRL_STATUS_POSITION_ERR   /**< Unable to reach target (non-fatal) */
} CtrlStatus_t;

/* ---------------------------------------------------------------------------
 * Public API
 * -----------------------------------------------------------------------*/

/**
 * @brief  Initialise the control layer.
 *
 * Reads the current ADC value, maps it to a position,
 * ensures the motor is stopped, and sets initial state.
 */
void Control_Init(void);

/**
 * @brief  Periodic processing – call from the super-loop.
 *
 * Reads ADC, updates current position, drives motor toward
 * the target, and handles errors.
 */
void Control_Task(void);

/**
 * @brief  Command the flap to move to a target position.
 * @param  pos  Target position [0..5].
 * @return CTRL_STATUS_OK on acceptance, CTRL_STATUS_ADC_ERROR if
 *         ADC is currently out of range.
 */
CtrlStatus_t Control_MoveToPosition(uint8_t pos);

/**
 * @brief  Stop the motor immediately.
 */
void Control_StopMotor(void);

/**
 * @brief  Get the current logical flap position.
 * @return Position index [0..5] or CTRL_POSITION_INVALID.
 */
uint8_t Control_GetCurrentPosition(void);

/**
 * @brief  Get the current target position.
 * @return Target position index [0..5] or CTRL_POSITION_INVALID.
 */
uint8_t Control_GetTargetPosition(void);

/**
 * @brief  Get the current control status.
 * @return CtrlStatus_t status code.
 */
CtrlStatus_t Control_GetStatus(void);

#ifdef __cplusplus
}
#endif

#endif /* CONTROL_LAYER_H */
