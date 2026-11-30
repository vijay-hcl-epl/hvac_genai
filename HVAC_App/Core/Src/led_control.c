/**
 * @file    led_control.c
 * @brief   LED Control Unit implementation
 *
 * Hardware mapping (STM32F407G-DISC1):
 *   PC13       — Power / status LED
 *   PC0..PC5   — Position indication green LEDs (positions 0–5)
 *
 * SWE Traceability: SWE-REQ-006, SWE-REQ-012, SWE-REQ-016,
 *                   SWE-REQ-026, SWE-REQ-028, SWE-REQ-029
 * LLD Reference:    SW-LLD-LED Control Unit
 */

#include "led_control.h"
#include "main.h"

/* ---------------------------------------------------------------------------
 * Pin definitions
 * --------------------------------------------------------------------------- */

/** Power / status LED */
#define LED_STATUS_PORT     GPIOC
#define LED_STATUS_PIN      GPIO_PIN_13

/** Position LED GPIO port (all on GPIOC) */
#define LED_POS_PORT        GPIOC

/** Position LED pins — PC0 .. PC5 */
static const uint16_t s_posLedPins[LED_NUM_POSITION_LEDS] =
{
    GPIO_PIN_0,  /* Position 0 */
    GPIO_PIN_1,  /* Position 1 */
    GPIO_PIN_2,  /* Position 2 */
    GPIO_PIN_3,  /* Position 3 */
    GPIO_PIN_4,  /* Position 4 */
    GPIO_PIN_5   /* Position 5 */
};

/* ---------------------------------------------------------------------------
 * Public API
 * --------------------------------------------------------------------------- */

void LedControl_Init(void)
{
    /* Turn on power / status LED (SWE-REQ-006, SWE-REQ-026) */
    LedControl_PowerOn();

    /* Turn off all position LEDs initially */
    LedControl_AllPositionOff();
}

void LedControl_SetPosition(uint8_t position)
{
    /* Turn off all position LEDs first (SWE-REQ-029: at most one ON) */
    LedControl_AllPositionOff();

    if (position < LED_NUM_POSITION_LEDS)
    {
        HAL_GPIO_WritePin(LED_POS_PORT, s_posLedPins[position], GPIO_PIN_SET);
    }
    /* else 0xFF or out-of-range: all remain OFF */
}

void LedControl_PowerOn(void)
{
    HAL_GPIO_WritePin(LED_STATUS_PORT, LED_STATUS_PIN, GPIO_PIN_SET);
}

void LedControl_PowerOff(void)
{
    HAL_GPIO_WritePin(LED_STATUS_PORT, LED_STATUS_PIN, GPIO_PIN_RESET);
}

void LedControl_AllPositionOff(void)
{
    uint8_t i;
    for (i = 0U; i < LED_NUM_POSITION_LEDS; i++)
    {
        HAL_GPIO_WritePin(LED_POS_PORT, s_posLedPins[i], GPIO_PIN_RESET);
    }
}
