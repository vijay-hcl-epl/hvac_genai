/**
 * @file    led_indication.c
 * @brief   LED Indication Unit – implementation.
 *
 * Power/status LED on PD12.
 * Position LEDs on PC0 – PC5 (at most one ON at a time).
 *
 * Traceability: SWE-REQ-003, SWE-REQ-010, SWE-REQ-019, SWE-REQ-021,
 *               SWE-REQ-030, SWE-REQ-039, SWE-REQ-040
 * LLD Reference: SW-LLD-LED Indication Unit
 */

#include "led_indication.h"
#include "config_calibration.h"
#include "position_sensing.h"
#include "main.h"

/* ---------------------------------------------------------------------------
 * Internal state
 * -------------------------------------------------------------------------*/
static uint8_t s_last_position = POSITION_INVALID;

/* ---------------------------------------------------------------------------
 * Internal helpers
 * -------------------------------------------------------------------------*/

/** Turn OFF all position LEDs (PC0-PC5). */
static void AllPositionLedsOff(void)
{
    uint8_t i;
    for (i = 0U; i < NUM_FLAP_POSITIONS; i++)
    {
        HAL_GPIO_WritePin(g_position_leds[i].port,
                          g_position_leds[i].pin,
                          GPIO_PIN_RESET);
    }
}

/* ---------------------------------------------------------------------------
 * Public API
 * -------------------------------------------------------------------------*/

void Led_Init(void)
{
    /* Turn on power / status LED (SWE-REQ-039). */
    HAL_GPIO_WritePin(STATUS_LED_PORT, STATUS_LED_PIN, GPIO_PIN_SET);

    /* Set position LEDs to initial position (SWE-REQ-019). */
    uint8_t pos = PosSense_GetCurrentPosition();
    Led_UpdatePosition(pos);
}

void Led_UpdatePosition(uint8_t position)
{
    if (position == s_last_position)
    {
        return;  /* No change – skip GPIO writes. */
    }

    /* Turn off all position LEDs first (guarantees at most one ON). */
    AllPositionLedsOff();

    if (position < NUM_FLAP_POSITIONS)
    {
        HAL_GPIO_WritePin(g_position_leds[position].port,
                          g_position_leds[position].pin,
                          GPIO_PIN_SET);
    }
    /* If POSITION_INVALID, all remain OFF. */

    s_last_position = position;
}

void Led_AllPositionOff(void)
{
    AllPositionLedsOff();
    s_last_position = POSITION_INVALID;
}
