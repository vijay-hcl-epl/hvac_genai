/**
 * @file    control_layer.c
 * @brief   Control Layer – implementation
 *
 * Traceability: SWE-REQ-003, SWE-REQ-005, SWE-REQ-006, SWE-REQ-009,
 *               SWE-REQ-010, SWE-REQ-013, SWE-REQ-016, SWE-REQ-019,
 *               SWE-REQ-021, SWE-REQ-022
 * LLD Reference: SW-LLD-Control Layer
 */

#include "control_layer.h"
#include "hal_layer.h"

/* ---------------------------------------------------------------------------
 * ADC-to-position mapping table  (12-bit ADC, 0..4095)
 *
 * Six equal bands spanning the full range.
 *   Position 0:    0 ..  682
 *   Position 1:  683 .. 1364
 *   Position 2: 1365 .. 2047
 *   Position 3: 2048 .. 2730
 *   Position 4: 2731 .. 3413
 *   Position 5: 3414 .. 4095
 *
 * Traceability: SWE-REQ-010, SWE-REQ-021
 * -----------------------------------------------------------------------*/
typedef struct
{
    uint16_t low;
    uint16_t high;
} AdcRange_t;

static const AdcRange_t adcRanges[CTRL_NUM_POSITIONS] =
{
    {    0U,  682U },   /* Position 0 – fully closed */
    {  683U, 1364U },   /* Position 1                */
    { 1365U, 2047U },   /* Position 2                */
    { 2048U, 2730U },   /* Position 3                */
    { 2731U, 3413U },   /* Position 4                */
    { 3414U, 4095U }    /* Position 5 – fully open   */
};

/* Hysteresis half-band to avoid oscillation near boundaries */
#define ADC_HYSTERESIS  (20U)

/* Motor default duty cycle during movement */
#define MOTOR_RUN_DUTY  (800U)

/* ---------------------------------------------------------------------------
 * Internal state
 * -----------------------------------------------------------------------*/
static uint8_t      currentPosition  = CTRL_POSITION_INVALID;
static uint8_t      targetPosition   = CTRL_POSITION_INVALID;
static CtrlStatus_t ctrlStatus       = CTRL_STATUS_OK;

/* ---------------------------------------------------------------------------
 * Internal helpers
 * -----------------------------------------------------------------------*/

/**
 * @brief  Map a raw 12-bit ADC value to a logical position.
 * @param  adc  Raw ADC value [0..4095].
 * @return Position index [0..5] or CTRL_POSITION_INVALID.
 */
static uint8_t MapAdcToPosition(uint16_t adc)
{
    uint8_t i;
    for (i = 0U; i < CTRL_NUM_POSITIONS; i++)
    {
        if ((adc >= adcRanges[i].low) && (adc <= adcRanges[i].high))
        {
            return i;
        }
    }
    return CTRL_POSITION_INVALID;
}

/**
 * @brief  Stop the motor and set duty to zero.
 */
static void StopMotorInternal(void)
{
    HAL_Layer_Motor_SetDirection(HAL_MOTOR_STOP);
    HAL_Layer_Motor_SetSpeed(0U);
}

/* ========================================================================= */
/*  Public API                                                               */
/* ========================================================================= */

void Control_Init(void)
{
    /* Ensure motor is off during initialisation  (SWE-REQ-003) */
    StopMotorInternal();

    /* Read potentiometer and determine initial position (SWE-REQ-006) */
    uint16_t adc = HAL_Layer_ADC_Read();
    if (adc == HAL_ADC_INVALID)
    {
        currentPosition = CTRL_POSITION_INVALID;
        ctrlStatus      = CTRL_STATUS_ADC_ERROR;
    }
    else
    {
        currentPosition = MapAdcToPosition(adc);
        if (currentPosition == CTRL_POSITION_INVALID)
        {
            ctrlStatus = CTRL_STATUS_ADC_ERROR;
        }
        else
        {
            ctrlStatus = CTRL_STATUS_OK;
        }
    }

    targetPosition = currentPosition;
}

void Control_Task(void)
{
    /* --- 1.  Read ADC and update current position (SWE-REQ-009) --- */
    uint16_t adc = HAL_Layer_ADC_Read();

    if (adc == HAL_ADC_INVALID)
    {
        /* ADC read failure – stop motor for safety (SWE-REQ-016) */
        StopMotorInternal();
        ctrlStatus = CTRL_STATUS_ADC_ERROR;
        return;
    }

    uint8_t mappedPos = MapAdcToPosition(adc);

    if (mappedPos == CTRL_POSITION_INVALID)
    {
        /* ADC value outside all defined ranges (SWE-REQ-016) */
        StopMotorInternal();
        ctrlStatus = CTRL_STATUS_ADC_ERROR;
        return;
    }

    currentPosition = mappedPos;

    /* --- 2.  If no target is set, nothing to do --- */
    if (targetPosition == CTRL_POSITION_INVALID)
    {
        StopMotorInternal();
        ctrlStatus = CTRL_STATUS_OK;
        return;
    }

    /* --- 3.  Target reached – stop motor (SWE-REQ-013) --- */
    if (currentPosition == targetPosition)
    {
        StopMotorInternal();
        if (ctrlStatus == CTRL_STATUS_MOVING)
        {
            ctrlStatus = CTRL_STATUS_OK;
        }
        return;
    }

    /* --- 4.  Move toward target (SWE-REQ-005, SWE-REQ-019) --- */
    if (currentPosition < targetPosition)
    {
        HAL_Layer_Motor_SetDirection(HAL_MOTOR_CW);
    }
    else
    {
        HAL_Layer_Motor_SetDirection(HAL_MOTOR_CCW);
    }
    HAL_Layer_Motor_SetSpeed(MOTOR_RUN_DUTY);
    ctrlStatus = CTRL_STATUS_MOVING;

    /* SWE-REQ-022: failure to reach target does not crash.
     * The control loop simply keeps trying; the system
     * remains responsive.                                 */
}

CtrlStatus_t Control_MoveToPosition(uint8_t pos)
{
    if (pos >= CTRL_NUM_POSITIONS)
    {
        return CTRL_STATUS_POSITION_ERR;
    }

    if (ctrlStatus == CTRL_STATUS_ADC_ERROR)
    {
        /* Attempt a fresh read; if still bad, reject */
        uint16_t adc = HAL_Layer_ADC_Read();
        if ((adc == HAL_ADC_INVALID) ||
            (MapAdcToPosition(adc) == CTRL_POSITION_INVALID))
        {
            return CTRL_STATUS_ADC_ERROR;
        }
        currentPosition = MapAdcToPosition(adc);
        ctrlStatus      = CTRL_STATUS_OK;
    }

    targetPosition = pos;
    return CTRL_STATUS_OK;
}

void Control_StopMotor(void)
{
    StopMotorInternal();
    targetPosition = currentPosition;
    if (ctrlStatus == CTRL_STATUS_MOVING)
    {
        ctrlStatus = CTRL_STATUS_OK;
    }
}

uint8_t Control_GetCurrentPosition(void)
{
    return currentPosition;
}

uint8_t Control_GetTargetPosition(void)
{
    return targetPosition;
}

CtrlStatus_t Control_GetStatus(void)
{
    return ctrlStatus;
}
