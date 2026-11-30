/**
 * @file    motor_control.c
 * @brief   Motor Control Unit – implementation.
 *
 * Drives the DC motor via L298N H-bridge:
 *   IN1 = PB0, IN2 = PB1 (direction)
 *   ENA = TIM3 CH1 / PC6 (PWM speed)
 *
 * Traceability: SWE-REQ-002, SWE-REQ-005, SWE-REQ-007, SWE-REQ-008,
 *               SWE-REQ-011, SWE-REQ-014, SWE-REQ-018, SWE-REQ-029,
 *               SWE-REQ-047
 * LLD Reference: SW-LLD-Motor Control Unit
 */

#include "motor_control.h"
#include "config_calibration.h"
#include "position_sensing.h"
#include "main.h"

/* BSP handle – defined in main.c */
extern TIM_HandleTypeDef htim3;

/* ---------------------------------------------------------------------------
 * Module-level state
 * -------------------------------------------------------------------------*/
static uint8_t    s_target_pos  = 0U;
static bool       s_running     = false;
static bool       s_target_set  = false;

/* ---------------------------------------------------------------------------
 * Internal helpers
 * -------------------------------------------------------------------------*/

/**
 * @brief  Set the H-bridge direction pins and start PWM.
 * @param  dir  Desired direction (STOP / CW / CCW).
 */
static void SetMotorDirection(MotorDir_t dir)
{
    switch (dir)
    {
        case MOTOR_DIR_CW:
            HAL_GPIO_WritePin(MOTOR_IN1_PORT, MOTOR_IN1_PIN, GPIO_PIN_SET);
            HAL_GPIO_WritePin(MOTOR_IN2_PORT, MOTOR_IN2_PIN, GPIO_PIN_RESET);
            break;

        case MOTOR_DIR_CCW:
            HAL_GPIO_WritePin(MOTOR_IN1_PORT, MOTOR_IN1_PIN, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(MOTOR_IN2_PORT, MOTOR_IN2_PIN, GPIO_PIN_SET);
            break;

        case MOTOR_DIR_STOP:
        default:
            HAL_GPIO_WritePin(MOTOR_IN1_PORT, MOTOR_IN1_PIN, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(MOTOR_IN2_PORT, MOTOR_IN2_PIN, GPIO_PIN_RESET);
            break;
    }
}

/**
 * @brief  Set PWM duty cycle (0 – 999).
 */
static void SetPwmDuty(uint32_t duty)
{
    __HAL_TIM_SET_COMPARE(&htim3, MOTOR_PWM_CHANNEL, duty);
}

/* ---------------------------------------------------------------------------
 * Public API
 * -------------------------------------------------------------------------*/

void Motor_Init(void)
{
    /* Ensure motor is OFF at power-up (SWE-REQ-018). */
    SetMotorDirection(MOTOR_DIR_STOP);
    SetPwmDuty(MOTOR_PWM_DUTY_STOP);

    /* Start the PWM timer (output stays low until duty > 0). */
    HAL_TIM_PWM_Start(&htim3, MOTOR_PWM_CHANNEL);

    s_running    = false;
    s_target_set = false;
    s_target_pos = PosSense_GetCurrentPosition();
}

void Motor_SetTarget(uint8_t target)
{
    if (target < NUM_FLAP_POSITIONS)
    {
        s_target_pos = target;
        s_target_set = true;
    }
}

void Motor_Update(void)
{
    uint8_t current_pos;
    uint16_t current_adc;
    uint16_t target_mid;

    if (!s_target_set)
    {
        return;
    }

    current_pos = PosSense_GetCurrentPosition();
    current_adc = PosSense_GetRawAdc();
    target_mid  = Config_GetPositionMidpoint(s_target_pos);

    /* ---- Target reached ---- */
    if (current_pos == s_target_pos)
    {
        if (s_running)
        {
            Motor_Stop();
        }
        return;
    }

    /* ---- ADC invalid – handled by error_handling; just stop here ---- */
    if (current_pos == POSITION_INVALID)
    {
        if (s_running)
        {
            Motor_Stop();
        }
        return;
    }

    /* ---- Determine direction ---- */
    if (current_adc < target_mid)
    {
        SetMotorDirection(MOTOR_DIR_CW);
    }
    else
    {
        SetMotorDirection(MOTOR_DIR_CCW);
    }

    SetPwmDuty(MOTOR_PWM_DUTY_RUN);
    s_running = true;
}

void Motor_Stop(void)
{
    SetMotorDirection(MOTOR_DIR_STOP);
    SetPwmDuty(MOTOR_PWM_DUTY_STOP);
    s_running = false;
}

bool Motor_IsRunning(void)
{
    return s_running;
}

uint8_t Motor_GetTarget(void)
{
    return s_target_pos;
}
