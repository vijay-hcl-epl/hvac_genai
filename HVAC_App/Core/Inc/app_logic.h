/**
 * @file    app_logic.h
 * @brief   Application Logic Unit – command interpretation, state management
 *
 * SWE Traceability: SWE-REQ-003, SWE-REQ-005, SWE-REQ-009,
 *                   SWE-REQ-016, SWE-REQ-023, SWE-REQ-027
 * LLD Reference:    SW-LLD-Application Logic Unit
 */

#ifndef APP_LOGIC_H
#define APP_LOGIC_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/** Number of supported logical flap positions */
#define APP_LOGIC_NUM_POSITIONS  (6U)

/** Application states */
typedef enum
{
    APP_STATE_IDLE    = 0U,  /**< Waiting for user command           */
    APP_STATE_MOVING  = 1U,  /**< Flap is moving toward target       */
    APP_STATE_HOLDING = 2U   /**< Target reached, motor stopped      */
} AppState_t;

/**
 * @brief  Initialise the Application Logic unit.
 *         Reads the current flap position, sets initial LED state.
 */
void AppLogic_Init(void);

/**
 * @brief  Run one application processing cycle.
 *         Checks for new commands, updates motor and LED states.
 */
void AppLogic_Process(void);

/**
 * @brief  Returns the current application state.
 * @return Current AppState_t value.
 */
AppState_t AppLogic_GetState(void);

/**
 * @brief  Returns the current target flap position.
 * @return Target position (0 .. APP_LOGIC_NUM_POSITIONS-1).
 */
uint8_t AppLogic_GetTargetPosition(void);

#ifdef __cplusplus
}
#endif

#endif /* APP_LOGIC_H */
