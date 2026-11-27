/**
 * @file actuator_driver.c
 * @brief Actuator Driver software unit - implementation
 *
 * Traceability:
 *   SWE-REQ-002 (TX_aIH5oOo5EfG9GrPeukoMzQ)
 *   SWE-REQ-003 (TX_aFbyAOo5EfG9GrPeukoMzQ)
 *   SWE-REQ-011 (TX_aOiDoOo5EfG9GrPeukoMzQ)
 * Architecture: Actuator Driver
 * LLD: SW-LLD-Actuator Driver (TX_HFZrEOpDEfG9GrPeukoMzQ)
 */

#include "actuator_driver.h"

/* ---------------------------------------------------------------------------
 * Internal data (LLD §2)
 * -------------------------------------------------------------------------*/

/** Motor control signal state. */
typedef enum
{
    MOTOR_STOPPED  = 0U,
    MOTOR_FORWARD  = 1U,
    MOTOR_REVERSE  = 2U
} MotorState_t;

static MotorState_t motor_state = MOTOR_STOPPED;

/* ---------------------------------------------------------------------------
 * Hardware abstraction stubs
 * -------------------------------------------------------------------------*/

static void HW_Motor_SetForward(void)
{
    /* Placeholder: set motor H-bridge to forward. */
}

static void HW_Motor_SetReverse(void)
{
    /* Placeholder: set motor H-bridge to reverse. */
}

static void HW_Motor_SetOff(void)
{
    /* Placeholder: disable motor H-bridge outputs. */
}

/* ---------------------------------------------------------------------------
 * Public API
 * -------------------------------------------------------------------------*/

void ActuatorDriver_Init(void)
{
    motor_state = MOTOR_STOPPED;
    HW_Motor_SetOff();
}

void ActuatorDriver_DriveForward(void)
{
    if (motor_state != MOTOR_FORWARD)
    {
        motor_state = MOTOR_FORWARD;
        HW_Motor_SetForward();
    }
}

void ActuatorDriver_DriveReverse(void)
{
    if (motor_state != MOTOR_REVERSE)
    {
        motor_state = MOTOR_REVERSE;
        HW_Motor_SetReverse();
    }
}

void ActuatorDriver_Stop(void)
{
    if (motor_state != MOTOR_STOPPED)
    {
        motor_state = MOTOR_STOPPED;
        HW_Motor_SetOff();
    }
}
