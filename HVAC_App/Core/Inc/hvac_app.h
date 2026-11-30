/**
 * @file    hvac_app.h
 * @brief   HVAC Application – top-level init and task coordination
 *
 * Provides the two mandatory application entry points called from main.c:
 *   - hvac_app_init()  — called once after peripheral initialisation
 *   - hvac_app_task()  — called repeatedly from the super-loop
 */

#ifndef HVAC_APP_H
#define HVAC_APP_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief  Initialise all HVAC application modules.
 *         Must be called once after HAL / MX peripheral init.
 */
void hvac_app_init(void);

/**
 * @brief  Execute one HVAC application processing cycle.
 *         Returns to caller; contains no infinite loop.
 */
void hvac_app_task(void);

#ifdef __cplusplus
}
#endif

#endif /* HVAC_APP_H */
