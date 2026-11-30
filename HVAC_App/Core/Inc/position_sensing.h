/**
 * @file    position_sensing.h
 * @brief   Position Sensing Unit – ADC-based potentiometer reading and
 *          logical flap position mapping.
 *
 * Traceability: SWE-REQ-004, SWE-REQ-013, SWE-REQ-031, SWE-REQ-033,
 *               SWE-REQ-041, SWE-REQ-042, SWE-REQ-043, SWE-REQ-045,
 *               SWE-REQ-048
 * LLD Reference: SW-LLD-Position Sensing Unit
 */

#ifndef POSITION_SENSING_H
#define POSITION_SENSING_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

/** Invalid / unknown position sentinel. */
#define POSITION_INVALID  0xFFU

/**
 * @brief  Initialise the position sensing module.
 *         Performs the first ADC read and maps it to a logical position.
 */
void PosSense_Init(void);

/**
 * @brief  Perform a single ADC conversion, update internal state,
 *         and map the result to a logical flap position.
 */
void PosSense_Update(void);

/**
 * @brief  Return the latest raw 12-bit ADC value.
 * @return ADC value 0 – 4095.
 */
uint16_t PosSense_GetRawAdc(void);

/**
 * @brief  Return the current logical flap position (0 – 5).
 *         Returns POSITION_INVALID if ADC is out of range.
 * @return Logical position or POSITION_INVALID.
 */
uint8_t PosSense_GetCurrentPosition(void);

/**
 * @brief  Check whether the latest ADC reading is within valid bounds.
 * @retval true   ADC value is within [ADC_VALID_MIN, ADC_VALID_MAX].
 * @retval false  ADC value is out of range.
 */
bool PosSense_IsAdcValid(void);

#ifdef __cplusplus
}
#endif

#endif /* POSITION_SENSING_H */
