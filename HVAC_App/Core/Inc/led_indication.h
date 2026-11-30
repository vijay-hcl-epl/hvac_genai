/**
 * @file    led_indication.h
 * @brief   LED Indication Unit – status and flap-position LED management.
 *
 * Traceability: SWE-REQ-003, SWE-REQ-010, SWE-REQ-019, SWE-REQ-021,
 *               SWE-REQ-030, SWE-REQ-039, SWE-REQ-040
 * LLD Reference: SW-LLD-LED Indication Unit
 */

#ifndef LED_INDICATION_H
#define LED_INDICATION_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/**
 * @brief  Initialise LED indication – turns on power LED and sets
 *         position LEDs to reflect the initial flap position.
 */
void Led_Init(void);

/**
 * @brief  Update position LEDs to reflect the current flap position.
 *         Ensures at most one green LED is ON.
 * @param  position  Logical position 0-5, or POSITION_INVALID.
 */
void Led_UpdatePosition(uint8_t position);

/**
 * @brief  Turn all position LEDs OFF (used during error state).
 */
void Led_AllPositionOff(void);

#ifdef __cplusplus
}
#endif

#endif /* LED_INDICATION_H */
