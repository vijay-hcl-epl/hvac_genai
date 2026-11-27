/**
 * @file actuator_driver.h
 * @brief Actuator Driver software unit - header
 *
 * Controls motor output to move the flap and stops the motor as required.
 *
 * Traceability:
 *   SWE-REQ-002 (TX_aIH5oOo5EfG9GrPeukoMzQ)
 *   SWE-REQ-003 (TX_aFbyAOo5EfG9GrPeukoMzQ)
 *   SWE-REQ-011 (TX_aOiDoOo5EfG9GrPeukoMzQ)
 * Architecture: Actuator Driver
 * LLD: SW-LLD-Actuator Driver (TX_HFZrEOpDEfG9GrPeukoMzQ)
 */

#ifndef ACTUATOR_DRIVER_H
#define ACTUATOR_DRIVER_H

#include <stdint.h>

/**
 * @brief Initialise the Actuator Driver module.
 *
 * Configures motor control output and ensures it is off.
 */
void ActuatorDriver_Init(void);

/**
 * @brief Drive the motor in the forward direction (increasing position).
 */
void ActuatorDriver_DriveForward(void);

/**
 * @brief Drive the motor in the reverse direction (decreasing position).
 */
void ActuatorDriver_DriveReverse(void);

/**
 * @brief Stop the motor control output.
 *
 * Called when target position is reached (SWE-REQ-003) or
 * ADC is out of range (SWE-REQ-011).
 */
void ActuatorDriver_Stop(void);

#endif /* ACTUATOR_DRIVER_H */
