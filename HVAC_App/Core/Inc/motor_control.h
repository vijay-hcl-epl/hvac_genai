/**
 * @file    motor_control.h
 * @brief   Motor Control Unit – DC motor direction and PWM speed control.
 *
 * Traceability: SWE-REQ-002, SWE-REQ-005, SWE-REQ-007, SWE-REQ-008,
 *               SWE-REQ-011, SWE-REQ-014, SWE-REQ-018, SWE-REQ-029,
 *               SWE-REQ-047
 * LLD Reference: SW-LLD-Motor Control Unit
 */

#ifndef MOTOR_CONTROL_H
#define MOTOR_CONTROL_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

/** Motor movement direction. */
typedef enum
{
    MOTOR_DIR_STOP = 0,   /**< Motor stopped (brake / coast).     */
    MOTOR_DIR_CW,         /**< Clockwise – towards higher pos.    */
    MOTOR_DIR_CCW          /**< Counter-clockwise – towards lower. */
} MotorDir_t;

/**
 * @brief  Initialise motor control – ensures motor is OFF at power-up.
 */
void Motor_Init(void);

/**
 * @brief  Set the target flap position for the motor controller.
 * @param  target  Logical position 0 – 5.
 */
void Motor_SetTarget(uint8_t target);

/**
 * @brief  Run one control cycle: compare current vs. target, drive motor.
 *         Call this periodically from the application task.
 */
void Motor_Update(void);

/**
 * @brief  Immediately stop the motor (emergency / error stop).
 */
void Motor_Stop(void);

/**
 * @brief  Check whether the motor is currently running.
 * @retval true  Motor is active.
 * @retval false Motor is stopped.
 */
bool Motor_IsRunning(void);

/**
 * @brief  Return the current target position.
 */
uint8_t Motor_GetTarget(void);

#ifdef __cplusplus
}
#endif

#endif /* MOTOR_CONTROL_H */
