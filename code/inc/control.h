/*****************************************************************************
 * @file    control.h
 * @brief   Control Layer - Public Interface
 *
 * Implements flap position control, command validation, error handling,
 * and mapping user requests to hardware actions via HAL.
 *
 * Architecture Reference: Control Layer
 * SWE Traceability:
 *   SWE-REQ-003, SWE-REQ-010, SWE-REQ-018, SWE-REQ-019, SWE-REQ-020,
 *   SWE-REQ-021, SWE-REQ-028, SWE-REQ-031, SWE-REQ-032
 * LLD Reference: SW-LLD-Control Layer
 *****************************************************************************/
#ifndef CONTROL_H
#define CONTROL_H

#include <stdint.h>
#include <stdbool.h>
#include "hal.h"

/*---------------------------------------------------------------------------
 * Constants
 *---------------------------------------------------------------------------*/

/** Maximum motor operation cycles before timeout (SWE-REQ-003, SWE-REQ-031) */
#define CTRL_MOTOR_TIMEOUT_CYCLES  1000U

/*---------------------------------------------------------------------------
 * Data Types
 *---------------------------------------------------------------------------*/

/** Control layer internal state (LLD: target, current, error) */
typedef struct {
    uint8_t  target_position;      /**< Commanded target flap position */
    uint8_t  current_position;     /**< Last known flap position from ADC */
    bool     motor_active;         /**< true if motor is currently running */
    bool     error_state;          /**< true if an error condition is active */
    uint16_t motor_run_counter;    /**< Counts cycles since motor was started */
} Ctrl_State_t;

/*---------------------------------------------------------------------------
 * Public API
 *---------------------------------------------------------------------------*/

/**
 * @brief Initialize control layer state.
 *        Reads current position from HAL and sets target = current.
 */
void CTRL_Init(void);

/**
 * @brief Validate a commanded position and initiate flap movement.
 *
 * SWE-REQ-010, SWE-REQ-018, SWE-REQ-020, SWE-REQ-032
 *
 * @param[in] target  Target flap position (0..HAL_FLAP_POSITION_COUNT-1).
 * @return true if command accepted, false if invalid.
 */
bool CTRL_SetTargetPosition(uint8_t target);

/**
 * @brief Periodic update function. Reads ADC, checks position, manages
 *        motor state, and handles timeout / out-of-range errors.
 *
 * SWE-REQ-003, SWE-REQ-019, SWE-REQ-028, SWE-REQ-031
 */
void CTRL_Update(void);

/**
 * @brief Get current flap position as known by the control layer.
 * @return Current logical flap position.
 */
uint8_t CTRL_GetCurrentPosition(void);

/**
 * @brief Check whether the control layer is in an error state.
 * @return true if error, false if normal.
 */
bool CTRL_IsError(void);

/**
 * @brief Check whether the motor is currently active.
 * @return true if motor is running.
 */
bool CTRL_IsMotorActive(void);

#endif /* CONTROL_H */
