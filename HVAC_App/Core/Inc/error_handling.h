/**
 * @file    error_handling.h
 * @brief   Error Handling Unit – safety checks and motor emergency stop.
 *
 * Traceability: SWE-REQ-005, SWE-REQ-009, SWE-REQ-017, SWE-REQ-035,
 *               SWE-REQ-050
 * LLD Reference: SW-LLD-Error Handling Unit
 */

#ifndef ERROR_HANDLING_H
#define ERROR_HANDLING_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdbool.h>

/**
 * @brief  Initialise the error handling module.
 */
void ErrHandler_Init(void);

/**
 * @brief  Run one error-check cycle.  Call periodically from the
 *         application task AFTER position sensing update.
 *
 * Actions:
 *   - If ADC out of range → stop motor.
 *   - Invalid commands already discarded by command handler.
 *   - System does not crash on failure to reach target.
 */
void ErrHandler_Update(void);

/**
 * @brief  Returns true if an ADC-out-of-range error is currently active.
 */
bool ErrHandler_IsAdcError(void);

#ifdef __cplusplus
}
#endif

#endif /* ERROR_HANDLING_H */
