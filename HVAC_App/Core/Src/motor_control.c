/**
 * @file    motor_control.c
 * @brief   Motor Control Unit implementation
 *
 * Hardware mapping (STM32F407G-DISC1 + L298N):
 *   PB0  — Motor IN1 (direction)
 *   PB1  — Motor IN2 (direction)
 *   PC6  — TIM3 CH1 PWM (motor enable / speed)
 *
 * SWE Traceability: SWE-REQ-011, SWE-REQ-013, SWE-REQ-014,
 *                   SWE-REQ-017, SWE-REQ-018, SWE-REQ-019,
 *                   SWE-REQ-030, SWE-REQ-031
 * LLD Reference:    SW-LLD-Motor Control Unit
 */

#include "motor_control.h"
#include "main.h"

/* ---------------------------------------------------------------------------
 * External peripheral handle (defined in main.c)
 * --------------------------------------------------------------------------- */
extern TIM_HandleTypeDef htim3;

/* ---------------------------------------------------------------------------
 * Pin definitions – motor driver
 * --------------------------------------------------------------------------- */
#define MOTOR_IN1_PORT   GPIOB
#define MOTOR_IN1_PIN    GPIO_PIN_0

#define MOTOR_IN2_PORT   GPIOB
#define MOTOR_IN2_PIN    GPIO_PIN_1

/* ---------------------------------------------------------------------------
 * Module-level variables
 * --------------------------------------------------------------------------- */
static MotorDir_t s_currentDir;
static bool       s_running;

/* ---------------------------------------------------------------------------
 * Public API
 * --------------------------------------------------------------------------- */

void MotorControl_Init(void)
{
    /* Ensure motor is OFF at start-up (SWE-REQ-011) */
    HAL_GPIO_WritePin(MOTOR_IN1_PORT, MOTOR_IN1_PIN, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(MOTOR_IN2_PORT, MOTOR_IN2_PIN, GPIO_PIN_RESET);

    /* Make sure PWM is stopped */
    (void)HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_1);

    s_currentDir = MOTOR_DIR_STOP;
    s_running    = false;
}

void MotorControl_Start(MotorDir_t dir)
{
    if (dir == MOTOR_DIR_CW)
    {
        HAL_GPIO_WritePin(MOTOR_IN1_PORT, MOTOR_IN1_PIN, GPIO_PIN_SET);
        HAL_GPIO_WritePin(MOTOR_IN2_PORT, MOTOR_IN2_PIN, GPIO_PIN_RESET);
    }
    else if (dir == MOTOR_DIR_CCW)
    {
        HAL_GPIO_WritePin(MOTOR_IN1_PORT, MOTOR_IN1_PIN, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(MOTOR_IN2_PORT, MOTOR_IN2_PIN, GPIO_PIN_SET);
    }
    else
    {
        /* Invalid direction – stop instead */
        MotorControl_Stop();
        return;
    }

    /* Start PWM for motor speed/enable */
    (void)HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);

    s_currentDir = dir;
    s_running    = true;
}

void MotorControl_Stop(void)
{
    /* Disable direction pins */
    HAL_GPIO_WritePin(MOTOR_IN1_PORT, MOTOR_IN1_PIN, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(MOTOR_IN2_PORT, MOTOR_IN2_PIN, GPIO_PIN_RESET);

    /* Stop PWM */
    (void)HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_1);

    s_currentDir = MOTOR_DIR_STOP;
    s_running    = false;
}

bool MotorControl_IsRunning(void)
{
    return s_running;
}

MotorDir_t MotorControl_GetDirection(void)
{
    return s_currentDir;
}
