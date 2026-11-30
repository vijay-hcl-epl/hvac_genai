/**
 * @file    config_calibration.c
 * @brief   Configuration & Calibration Unit – constant data definitions.
 *
 * Traceability: SWE-REQ-012, SWE-REQ-013, SWE-REQ-034, SWE-REQ-046
 * LLD Reference: SW-LLD-Configuration & Calibration Unit
 */

#include "config_calibration.h"

/* ---------------------------------------------------------------------------
 * ADC-to-position range table
 *
 * 12-bit ADC (0-4095) divided into 6 equal bands:
 *   Pos 0 :    0 –  682   (fully closed)
 *   Pos 1 :  683 – 1364   (slightly open)
 *   Pos 2 : 1365 – 2047   (medium)
 *   Pos 3 : 2048 – 2730   (more open)
 *   Pos 4 : 2731 – 3413   (mostly open)
 *   Pos 5 : 3414 – 4095   (fully open)
 * -------------------------------------------------------------------------*/
const FlapPosRange_t g_flap_ranges[NUM_FLAP_POSITIONS] =
{
    {    0U,  682U },   /* Position 0 – fully closed   */
    {  683U, 1364U },   /* Position 1 – slightly open   */
    { 1365U, 2047U },   /* Position 2 – medium          */
    { 2048U, 2730U },   /* Position 3 – more open       */
    { 2731U, 3413U },   /* Position 4 – mostly open     */
    { 3414U, 4095U },   /* Position 5 – fully open      */
};

/* ---------------------------------------------------------------------------
 * Position LED GPIO map   (PC0 – PC5)
 * -------------------------------------------------------------------------*/
const LedGpioMap_t g_position_leds[NUM_FLAP_POSITIONS] =
{
    { GPIOC, GPIO_PIN_0 },   /* Position 0 */
    { GPIOC, GPIO_PIN_1 },   /* Position 1 */
    { GPIOC, GPIO_PIN_2 },   /* Position 2 */
    { GPIOC, GPIO_PIN_3 },   /* Position 3 */
    { GPIOC, GPIO_PIN_4 },   /* Position 4 */
    { GPIOC, GPIO_PIN_5 },   /* Position 5 */
};

/**
 * @brief  Return the nominal ADC midpoint for a given logical position.
 * @param  position  Logical flap position (0 .. NUM_FLAP_POSITIONS-1).
 * @return Midpoint ADC value, or 0 if position is out of range.
 */
uint16_t Config_GetPositionMidpoint(uint8_t position)
{
    if (position >= NUM_FLAP_POSITIONS)
    {
        return 0U;
    }
    return (uint16_t)(((uint32_t)g_flap_ranges[position].adc_min +
                       (uint32_t)g_flap_ranges[position].adc_max) / 2U);
}
