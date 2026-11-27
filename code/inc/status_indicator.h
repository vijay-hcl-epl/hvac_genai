/**
 * @file status_indicator.h
 * @brief Status Indicator software unit - header
 *
 * Controls LEDs for flap position and system power status indication.
 *
 * Traceability:
 *   SWE-REQ-005 (TX_aNmPgOo5EfG9GrPeukoMzQ)
 *   SWE-REQ-008 (TX_aMfcQOo5EfG9GrPeukoMzQ)
 * Architecture: Status Indicator
 * LLD: SW-LLD-Status Indicator (TX_HHKloOpDEfG9GrPeukoMzQ)
 */

#ifndef STATUS_INDICATOR_H
#define STATUS_INDICATOR_H

#include <stdint.h>
#include <stdbool.h>

/**
 * @brief Initialise the Status Indicator module.
 *
 * Configures LED outputs and sets them to a default off state.
 */
void StatusIndicator_Init(void);

/**
 * @brief Update LED outputs based on current system status.
 *
 * Sets flap-position LEDs and power-status LED according to
 * real-time system data (SWE-REQ-008).
 * Called in response to changes in system status (SWE-REQ-005).
 *
 * @param[in] flap_position   Current discrete flap position (0..4).
 * @param[in] power_ok        true if system power is normal, false otherwise.
 */
void StatusIndicator_Update(uint8_t flap_position, bool power_ok);

#endif /* STATUS_INDICATOR_H */
