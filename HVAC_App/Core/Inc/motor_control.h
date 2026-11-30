/**
 * @file    motor_control.h
 * @brief   Motor Control Unit – actuation, direction, safe stop
 *
 * SWE Traceability: SWE-REQ-011, SWE-REQ-013, SWE-REQ-014,
 *                   SWE-REQ-017, SWE-REQ-018, SWE-REQ-019,
 *                   SWE-REQ-030, SWE-REQ-031
 * LLD Reference:    SW-LLD-Motor Control Unit
 */

#ifndef MOTOR_CONTROL_H
#define MOTOR_CONTROL_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

/** Motor direction */
typedef enum
{
    MOTOR_DIR_STOP = 0U,  /**< Motor stopped / brake        */
    MOTOR_DIR_CW   = 1U,  /**< Clockwise (position increase)  */
    MOTOR_DIR_CCW  = 2U   /**< Counter-clockwise (position decrease) */
} MotorDir_t;

/**
 * @brief  Initialise the Motor Control unit.
 *         Ensures motor outputs are OFF (safe state).
 */
void MotorControl_Init(void);

/**
 * @brief  Start the motor in the given direction.
 * @param  dir  MOTOR_DIR_CW or MOTOR_DIR_CCW.
 */
void MotorControl_Start(MotorDir_t dir);

/**
 * @brief  Stop the motor (safe stop).
 */
void MotorControl_Stop(void);

/**
 * @brief  Returns whether the motor is currently running.
 * @retval true  Motor is running.
 * @retval false Motor is stopped.
 */
bool MotorControl_IsRunning(void);

/**
 * @brief  Returns the current motor direction.
 * @return Current MotorDir_t value.
 */
MotorDir_t MotorControl_GetDirection(void);

#ifdef __cplusplus
}
#endif

#endif /* MOTOR_CONTROL_H */
