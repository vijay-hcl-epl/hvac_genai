/**
 * @file    position_sensing.c
 * @brief   Position Sensing Unit – implementation.
 *
 * Reads the potentiometer via ADC1 Channel 0 (PA0), converts the 12-bit
 * raw value to a logical flap position using the configuration table.
 *
 * Traceability: SWE-REQ-004, SWE-REQ-013, SWE-REQ-031, SWE-REQ-033,
 *               SWE-REQ-041, SWE-REQ-042, SWE-REQ-043, SWE-REQ-045,
 *               SWE-REQ-048
 * LLD Reference: SW-LLD-Position Sensing Unit
 */

#include "position_sensing.h"
#include "config_calibration.h"
#include "main.h"

/* BSP handle – defined in main.c */
extern ADC_HandleTypeDef hadc1;

/* ---------------------------------------------------------------------------
 * Module-level state
 * -------------------------------------------------------------------------*/
static uint16_t s_raw_adc      = 0U;
static uint8_t  s_current_pos  = POSITION_INVALID;
static bool     s_adc_valid    = false;

/* ---------------------------------------------------------------------------
 * Internal helpers
 * -------------------------------------------------------------------------*/

/**
 * @brief  Perform a single software-triggered ADC conversion and return
 *         the 12-bit result.
 * @return Raw ADC value (0 – 4095) or 0 on timeout.
 */
static uint16_t ReadAdc(void)
{
    uint16_t value = 0U;

    HAL_ADC_Start(&hadc1);
    if (HAL_ADC_PollForConversion(&hadc1, 10U) == HAL_OK)
    {
        value = (uint16_t)HAL_ADC_GetValue(&hadc1);
    }
    HAL_ADC_Stop(&hadc1);

    return value;
}

/**
 * @brief  Map a raw ADC value to a logical position using the config table.
 * @param  adc_val  Raw ADC reading.
 * @return Logical position 0-5 or POSITION_INVALID.
 */
static uint8_t MapAdcToPosition(uint16_t adc_val)
{
    uint8_t pos;
    for (pos = 0U; pos < NUM_FLAP_POSITIONS; pos++)
    {
        if ((adc_val >= g_flap_ranges[pos].adc_min) &&
            (adc_val <= g_flap_ranges[pos].adc_max))
        {
            return pos;
        }
    }
    return POSITION_INVALID;
}

/* ---------------------------------------------------------------------------
 * Public API
 * -------------------------------------------------------------------------*/

void PosSense_Init(void)
{
    s_raw_adc = ReadAdc();

    if ((s_raw_adc >= ADC_VALID_MIN) && (s_raw_adc <= ADC_VALID_MAX))
    {
        s_adc_valid   = true;
        s_current_pos = MapAdcToPosition(s_raw_adc);
    }
    else
    {
        s_adc_valid   = false;
        s_current_pos = POSITION_INVALID;
    }
}

void PosSense_Update(void)
{
    s_raw_adc = ReadAdc();

    if ((s_raw_adc >= ADC_VALID_MIN) && (s_raw_adc <= ADC_VALID_MAX))
    {
        s_adc_valid   = true;
        s_current_pos = MapAdcToPosition(s_raw_adc);
    }
    else
    {
        s_adc_valid   = false;
        s_current_pos = POSITION_INVALID;
    }
}

uint16_t PosSense_GetRawAdc(void)
{
    return s_raw_adc;
}

uint8_t PosSense_GetCurrentPosition(void)
{
    return s_current_pos;
}

bool PosSense_IsAdcValid(void)
{
    return s_adc_valid;
}
