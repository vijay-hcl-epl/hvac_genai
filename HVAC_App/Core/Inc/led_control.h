/**
 * @file    led_control.h
 * @brief   LED Control Unit – power/status and position indication
 *
 * SWE Traceability: SWE-REQ-006, SWE-REQ-012, SWE-REQ-016,
 *                   SWE-REQ-026, SWE-REQ-028, SWE-REQ-029
 * LLD Reference:    SW-LLD-LED Control Unit
 */

#ifndef LED_CONTROL_H
#define LED_CONTROL_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/** Total number of position LEDs */
#define LED_NUM_POSITION_LEDS  (6U)

/**
 * @brief  Initialise the LED Control unit.
 *         Turns on the power/status LED.
 */
void LedControl_Init(void);

/**
 * @brief  Update the position LEDs to reflect the current flap position.
 *         Ensures at most one green LED is ON at a time.
 * @param  position  Logical flap position (0 .. LED_NUM_POSITION_LEDS-1),
 *                   or 0xFF to turn all position LEDs OFF.
 */
void LedControl_SetPosition(uint8_t position);

/**
 * @brief  Turn the power/status LED ON.
 */
void LedControl_PowerOn(void);

/**
 * @brief  Turn the power/status LED OFF.
 */
void LedControl_PowerOff(void);

/**
 * @brief  Turn all position LEDs OFF.
 */
void LedControl_AllPositionOff(void);

#ifdef __cplusplus
}
#endif

#endif /* LED_CONTROL_H */
