/**
 * @file sensor_acquisition.h
 * @brief Sensor Acquisition software unit - header
 *
 * Acquires and processes sensor data to determine current flap position.
 * Monitors ADC range validity.
 *
 * Traceability:
 *   SWE-REQ-004 (TX_aMKsIOo5EfG9GrPeukoMzQ)
 *   SWE-REQ-011 (TX_aOiDoOo5EfG9GrPeukoMzQ)
 * Architecture: Sensor Acquisition
 * LLD: SW-LLD-Sensor Acquisition (TX_HJzC4OpDEfG9GrPeukoMzQ)
 */

#ifndef SENSOR_ACQUISITION_H
#define SENSOR_ACQUISITION_H

#include <stdint.h>
#include <stdbool.h>

/** Expected ADC range boundaries for flap position sensor. */
#define SENSOR_ADC_MIN  100U
#define SENSOR_ADC_MAX  900U

/**
 * @brief Initialise the Sensor Acquisition module.
 *
 * Prepares the ADC hardware interface and clears internal buffers.
 */
void SensorAcquisition_Init(void);

/**
 * @brief Read the current ADC value for flap position.
 *
 * Acquires a new sample from ADC hardware, checks range validity
 * (SWE-REQ-011), and stores the result.
 *
 * @param[out] adc_value  Pointer to store the raw ADC reading.
 * @return true if the reading is within the expected range, false otherwise.
 */
bool SensorAcquisition_Read(uint16_t *adc_value);

/**
 * @brief Get the processed flap position derived from the last valid reading.
 *
 * @return Flap position index (0..N) corresponding to discrete positions.
 */
uint8_t SensorAcquisition_GetFlapPosition(void);

#endif /* SENSOR_ACQUISITION_H */
