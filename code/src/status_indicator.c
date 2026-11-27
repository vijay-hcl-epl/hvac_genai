/**
 * @file status_indicator.c
 * @brief Status Indicator software unit - implementation
 *
 * Traceability:
 *   SWE-REQ-005 (TX_aNmPgOo5EfG9GrPeukoMzQ)
 *   SWE-REQ-008 (TX_aMfcQOo5EfG9GrPeukoMzQ)
 * Architecture: Status Indicator
 * LLD: SW-LLD-Status Indicator (TX_HHKloOpDEfG9GrPeukoMzQ)
 */

#include "status_indicator.h"

/* ---------------------------------------------------------------------------
 * Internal data (LLD §2)
 * -------------------------------------------------------------------------*/

/** Cached LED status for flap position. */
static uint8_t led_flap_position = 0U;

/** Cached LED status for power indication. */
static bool    led_power_status = false;

/* ---------------------------------------------------------------------------
 * Hardware abstraction stubs
 * -------------------------------------------------------------------------*/

/**
 * @brief Set the flap-position LED bank to reflect a position value.
 *
 * Stub – actual GPIO writes are hardware-dependent.
 */
static void HW_LED_SetFlapPosition(uint8_t position)
{
    (void)position;
}

/**
 * @brief Set the power-status LED.
 *
 * Stub – actual GPIO write is hardware-dependent.
 */
static void HW_LED_SetPowerStatus(bool on)
{
    (void)on;
}

/* ---------------------------------------------------------------------------
 * Public API
 * -------------------------------------------------------------------------*/

void StatusIndicator_Init(void)
{
    led_flap_position = 0U;
    led_power_status  = false;

    HW_LED_SetFlapPosition(0U);
    HW_LED_SetPowerStatus(false);
}

void StatusIndicator_Update(uint8_t flap_position, bool power_ok)
{
    /* SWE-REQ-005: update LEDs in response to status changes. */
    if ((flap_position != led_flap_position) || (power_ok != led_power_status))
    {
        led_flap_position = flap_position;
        led_power_status  = power_ok;

        /* SWE-REQ-008: indicate current flap position and power status. */
        HW_LED_SetFlapPosition(flap_position);
        HW_LED_SetPowerStatus(power_ok);
    }
}
