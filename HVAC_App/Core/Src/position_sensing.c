/**
 * @file    position_sensing.c
 * @brief   Position Sensing Unit implementation
 *
 * SWE Traceability: SWE-REQ-004, SWE-REQ-010, SWE-REQ-013,
 *                   SWE-REQ-020, SWE-REQ-025, SWE-REQ-027, SWE-REQ-032
 * LLD Reference:    SW-LLD-Position Sensing Unit
 */

#include "position_sensing.h"
#include "main.h"

/* ---------------------------------------------------------------------------
 * External peripheral handle (defined in main.c)
 * --------------------------------------------------------------------------- */
extern ADC_HandleTypeDef hadc1;

/* ---------------------------------------------------------------------------
 * Position-to-ADC mapping
 *
 * 12-bit ADC (0 .. 4095) divided into 6 zones.
 * Each zone is defined by [low, high] inclusive boundaries.
 * --------------------------------------------------------------------------- */

/** ADC range per logical position */
typedef struct
{
    uint16_t low;
    uint16_t high;
} AdcRange_t;

static const AdcRange_t s_adcRanges[POS_NUM_POSITIONS] =
{
    {    0U,  682U },  /* Position 0 – fully closed     */
    {  683U, 1365U },  /* Position 1 – slightly open     */
    { 1366U, 2047U },  /* Position 2 – medium            */
    { 2048U, 2730U },  /* Position 3 – more open         */
    { 2731U, 3413U },  /* Position 4 – mostly open       */
    { 3414U, 4095U }   /* Position 5 – fully open        */
};

/* ---------------------------------------------------------------------------
 * Module-level variables
 * --------------------------------------------------------------------------- */

static uint16_t s_rawAdc;
static uint8_t  s_currentPosition;
static bool     s_positionValid;

/* ---------------------------------------------------------------------------
 * Internal helpers
 * --------------------------------------------------------------------------- */

/**
 * @brief  Read ADC1 (blocking, single conversion) and return the 12-bit value.
 * @return ADC conversion result 0..4095, or 0 on timeout.
 */
static uint16_t ReadADC(void)
{
    uint16_t adcVal = 0U;

    if (HAL_ADC_Start(&hadc1) == HAL_OK)
    {
        if (HAL_ADC_PollForConversion(&hadc1, 10U) == HAL_OK)
        {
            adcVal = (uint16_t)HAL_ADC_GetValue(&hadc1);
        }
        (void)HAL_ADC_Stop(&hadc1);
    }
    return adcVal;
}

/**
 * @brief  Map a raw ADC value to a logical position.
 * @param  adc  12-bit ADC value.
 * @return Logical position 0..5, or POS_INVALID_POSITION if out of range.
 */
static uint8_t MapAdcToPosition(uint16_t adc)
{
    uint8_t pos;
    for (pos = 0U; pos < POS_NUM_POSITIONS; pos++)
    {
        if ((adc >= s_adcRanges[pos].low) && (adc <= s_adcRanges[pos].high))
        {
            return pos;
        }
    }
    return POS_INVALID_POSITION;
}

/* ---------------------------------------------------------------------------
 * Public API
 * --------------------------------------------------------------------------- */

void PositionSensing_Init(void)
{
    s_rawAdc         = ReadADC();
    s_currentPosition = MapAdcToPosition(s_rawAdc);
    s_positionValid  = (s_currentPosition != POS_INVALID_POSITION);
}

void PositionSensing_Update(void)
{
    s_rawAdc         = ReadADC();
    s_currentPosition = MapAdcToPosition(s_rawAdc);
    s_positionValid  = (s_currentPosition != POS_INVALID_POSITION);
}

uint8_t PositionSensing_GetPosition(void)
{
    return s_currentPosition;
}

uint16_t PositionSensing_GetRawADC(void)
{
    return s_rawAdc;
}

bool PositionSensing_IsValid(void)
{
    return s_positionValid;
}
