/**
 * @file sensor_acquisition.c
 * @brief Sensor Acquisition software unit - implementation
 *
 * Traceability:
 *   SWE-REQ-004 (TX_aMKsIOo5EfG9GrPeukoMzQ)
 *   SWE-REQ-011 (TX_aOiDoOo5EfG9GrPeukoMzQ)
 * Architecture: Sensor Acquisition
 * LLD: SW-LLD-Sensor Acquisition (TX_HJzC4OpDEfG9GrPeukoMzQ)
 */

#include "sensor_acquisition.h"

/* ---------------------------------------------------------------------------
 * Internal data (LLD §2)
 * -------------------------------------------------------------------------*/

/** Sensor data buffer – last raw ADC reading. */
static uint16_t sensor_data_buffer = 0U;

/** Last computed flap position. */
static uint8_t  flap_position = 0U;

/* ---------------------------------------------------------------------------
 * Hardware abstraction stub
 * -------------------------------------------------------------------------*/

/**
 * @brief Read raw value from ADC hardware.
 *
 * Stub – actual ADC register access is hardware-dependent.
 *
 * @return Raw ADC count.
 */
static uint16_t ADC_ReadRaw(void)
{
    /* Placeholder: return mid-range value. */
    return 500U;
}

/* ---------------------------------------------------------------------------
 * Private helpers
 * -------------------------------------------------------------------------*/

/**
 * @brief Convert a valid ADC reading to a discrete flap position.
 *
 * Maps the ADC range [SENSOR_ADC_MIN .. SENSOR_ADC_MAX] linearly
 * onto discrete positions 0..4.
 */
static uint8_t ConvertAdcToPosition(uint16_t adc_val)
{
    uint16_t range = SENSOR_ADC_MAX - SENSOR_ADC_MIN;
    uint16_t offset = adc_val - SENSOR_ADC_MIN;
    uint8_t  pos = (uint8_t)((offset * 4U) / range);

    if (pos > 4U)
    {
        pos = 4U;
    }
    return pos;
}

/* ---------------------------------------------------------------------------
 * Public API
 * -------------------------------------------------------------------------*/

void SensorAcquisition_Init(void)
{
    sensor_data_buffer = 0U;
    flap_position      = 0U;
}

bool SensorAcquisition_Read(uint16_t *adc_value)
{
    uint16_t raw;
    bool     in_range;

    /* SWE-REQ-004: continuously acquire sensor data. */
    raw = ADC_ReadRaw();
    sensor_data_buffer = raw;

    /* SWE-REQ-011: check ADC reading is within expected range. */
    in_range = (raw >= SENSOR_ADC_MIN) && (raw <= SENSOR_ADC_MAX);

    if (in_range)
    {
        flap_position = ConvertAdcToPosition(raw);
    }

    if (adc_value != (void *)0)
    {
        *adc_value = raw;
    }

    return in_range;
}

uint8_t SensorAcquisition_GetFlapPosition(void)
{
    return flap_position;
}
