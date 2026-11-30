/*****************************************************************************
 * @file    control.c
 * @brief   Control Layer - Implementation
 *
 * Architecture Reference: Control Layer
 * SWE Traceability:
 *   SWE-REQ-003, SWE-REQ-010, SWE-REQ-018, SWE-REQ-019, SWE-REQ-020,
 *   SWE-REQ-021, SWE-REQ-028, SWE-REQ-031, SWE-REQ-032
 * LLD Reference: SW-LLD-Control Layer
 *****************************************************************************/

#include "control.h"

/*---------------------------------------------------------------------------
 * Module-level state
 *---------------------------------------------------------------------------*/
static Ctrl_State_t g_ctrl;

/*---------------------------------------------------------------------------
 * Public API Implementation
 *---------------------------------------------------------------------------*/

void CTRL_Init(void)
{
    uint16_t adc_val;

    g_ctrl.target_position   = 0U;
    g_ctrl.current_position  = 0U;
    g_ctrl.motor_active      = false;
    g_ctrl.error_state       = false;
    g_ctrl.motor_run_counter = 0U;

    /* Read the initial position from ADC via HAL */
    adc_val = HAL_ADC_Read();
    g_ctrl.current_position = HAL_ADC_MapToPosition(adc_val);
    g_ctrl.target_position  = g_ctrl.current_position;
}

/* SWE-REQ-010, SWE-REQ-018, SWE-REQ-020, SWE-REQ-032 */
bool CTRL_SetTargetPosition(uint8_t target)
{
    /* Validate: must be within allowed positions (SWE-REQ-032) */
    if (target >= HAL_FLAP_POSITION_COUNT)
    {
        /* Invalid command - reject silently (SWE-REQ-021) */
        return false;
    }

    g_ctrl.target_position   = target;
    g_ctrl.error_state       = false;
    g_ctrl.motor_run_counter = 0U;

    /* Determine motor direction (SWE-REQ-018, SWE-REQ-020) */
    if (target > g_ctrl.current_position)
    {
        HAL_Motor_SetDirection(HAL_MOTOR_DIR_CW);
        g_ctrl.motor_active = true;
    }
    else if (target < g_ctrl.current_position)
    {
        HAL_Motor_SetDirection(HAL_MOTOR_DIR_CCW);
        g_ctrl.motor_active = true;
    }
    else
    {
        /* Already at target - no movement needed */
        HAL_Motor_SetDirection(HAL_MOTOR_DIR_STOP);
        g_ctrl.motor_active = false;
    }

    return true;
}

/* SWE-REQ-003, SWE-REQ-019, SWE-REQ-028, SWE-REQ-031 */
void CTRL_Update(void)
{
    uint16_t adc_val;
    uint8_t  pos;

    /* Read current ADC value (SWE-REQ-019) */
    adc_val = HAL_ADC_Read();

    /* Check ADC in range (SWE-REQ-028) */
    if (!HAL_ADC_IsInRange(adc_val))
    {
        /* ADC out of expected range - stop motor, set error */
        HAL_Motor_SetDirection(HAL_MOTOR_DIR_STOP);
        g_ctrl.motor_active = false;
        g_ctrl.error_state  = true;
        return;
    }

    pos = HAL_ADC_MapToPosition(adc_val);
    g_ctrl.current_position = pos;

    /* Update green LEDs to reflect current position */
    HAL_LED_UpdatePosition(pos);

    if (g_ctrl.motor_active)
    {
        /* Increment timeout counter (SWE-REQ-003, SWE-REQ-031) */
        g_ctrl.motor_run_counter++;

        if (pos == g_ctrl.target_position)
        {
            /* Reached target - stop motor (SWE-REQ-010) */
            HAL_Motor_SetDirection(HAL_MOTOR_DIR_STOP);
            g_ctrl.motor_active      = false;
            g_ctrl.motor_run_counter = 0U;
        }
        else if (g_ctrl.motor_run_counter >= CTRL_MOTOR_TIMEOUT_CYCLES)
        {
            /* Timeout - deactivate motor (SWE-REQ-003, SWE-REQ-031) */
            HAL_Motor_SetDirection(HAL_MOTOR_DIR_STOP);
            g_ctrl.motor_active      = false;
            g_ctrl.motor_run_counter = 0U;
            g_ctrl.error_state       = true;
        }
        else
        {
            /* Motor still running towards target - no action */
        }
    }
}

uint8_t CTRL_GetCurrentPosition(void)
{
    return g_ctrl.current_position;
}

bool CTRL_IsError(void)
{
    return g_ctrl.error_state;
}

bool CTRL_IsMotorActive(void)
{
    return g_ctrl.motor_active;
}
