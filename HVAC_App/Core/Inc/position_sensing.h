/**
 * @file    position_sensing.h
 * @brief   Position Sensing Unit – ADC acquisition, position mapping,
 *          range validation
 *
 * SWE Traceability: SWE-REQ-004, SWE-REQ-010, SWE-REQ-013,
 *                   SWE-REQ-020, SWE-REQ-025, SWE-REQ-027, SWE-REQ-032
 * LLD Reference:    SW-LLD-Position Sensing Unit
 */

#ifndef POSITION_SENSING_H
#define POSITION_SENSING_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include <stdbool.h>

/** Total number of discrete flap positions */
#define POS_NUM_POSITIONS       (6U)

/** ADC value considered invalid / out-of-range sentinel */
#define POS_INVALID_POSITION    (0xFFU)

/**
 * @brief  Initialise the Position Sensing unit.
 *         Performs the first ADC read and maps to a logical position.
 */
void PositionSensing_Init(void);

/**
 * @brief  Sample the ADC and update the internal position.
 *         Call this periodically from the main loop.
 */
void PositionSensing_Update(void);

/**
 * @brief  Returns the current logical flap position.
 * @return Logical position 0 .. POS_NUM_POSITIONS-1,
 *         or POS_INVALID_POSITION if the ADC value is out of range.
 */
uint8_t PositionSensing_GetPosition(void);

/**
 * @brief  Returns the raw 12-bit ADC value from the last sample.
 * @return ADC value 0 .. 4095.
 */
uint16_t PositionSensing_GetRawADC(void);

/**
 * @brief  Indicates whether the last ADC reading was within a valid range.
 * @retval true  Position is valid.
 * @retval false ADC value was outside the expected range.
 */
bool PositionSensing_IsValid(void);

#ifdef __cplusplus
}
#endif

#endif /* POSITION_SENSING_H */
