/**
 * @file    hvac_app.h
 * @brief   HVAC Application Integration Unit – top-level init and task.
 *
 * Provides the fixed application integration contract:
 *   void hvac_app_init(void);
 *   void hvac_app_task(void);
 *
 * Coordinates all software units defined in the architecture:
 *   Command Handler, Position Sensing, Motor Control,
 *   LED Indication, Configuration & Calibration, Error Handling.
 *
 * Traceability: All SWE-REQ-001 through SWE-REQ-050.
 * Architecture Reference: SW-ARCH-001 (Component-based Architecture).
 */

#ifndef HVAC_APP_H
#define HVAC_APP_H

#ifdef __cplusplus
extern "C" {
#endif

/**
 * @brief  One-time application initialisation.
 *         Call after all BSP/HAL peripherals are initialised.
 */
void hvac_app_init(void);

/**
 * @brief  Single application processing cycle.
 *         Call repeatedly from the main super-loop.
 *         Contains no infinite loop or blocking operation.
 */
void hvac_app_task(void);

#ifdef __cplusplus
}
#endif

#endif /* HVAC_APP_H */
