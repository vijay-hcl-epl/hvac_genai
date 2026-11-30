/**
 * @file    hvac_app.h
 * @brief   HVAC Application Integration – top-level init and task API
 *
 * Provides the fixed application entry points that are called from main.c.
 *
 * Traceability: All SWE-REQ-001..SWE-REQ-023
 * Architecture Reference: Layered Architecture integration
 */

#ifndef HVAC_APP_H
#define HVAC_APP_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief  Initialise the HVAC application.
 *
 * Initialises the HAL layer, control layer, and application layer
 * in dependency order.  Must be called once after all MX_xxx_Init()
 * calls in main().
 */
void hvac_app_init(void);

/**
 * @brief  Execute one HVAC application processing cycle.
 *
 * Runs the control layer task followed by the application layer task.
 * Returns to its caller – contains no infinite loop.
 */
void hvac_app_task(void);

#ifdef __cplusplus
}
#endif

#endif /* HVAC_APP_H */
