/**
 * @file    hvac_app.c
 * @brief   HVAC Application Integration – implementation
 *
 * Coordinates initialisation and runtime dispatch across the
 * layered architecture (HAL → Control → Application).
 *
 * Traceability: All SWE-REQ-001..SWE-REQ-023
 * Architecture Reference: Layered Architecture integration
 */

#include "hvac_app.h"
#include "hal_layer.h"
#include "control_layer.h"
#include "app_layer.h"

/* ========================================================================= */
/*  Public API                                                               */
/* ========================================================================= */

void hvac_app_init(void)
{
    /* Layer initialisation order: HAL → Control → Application */
    HAL_Layer_Init();    /* Start PWM, motor off, UART Rx ready   */
    Control_Init();      /* Read ADC, map position, motor stopped  */
    App_Init();          /* Power LED on, position LED, UART msg   */
}

void hvac_app_task(void)
{
    /* Control layer first: read ADC, drive motor, handle errors */
    Control_Task();

    /* Application layer second: process commands, update LEDs   */
    App_Task();
}
