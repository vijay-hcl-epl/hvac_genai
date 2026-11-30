/**
 * @file    error_handling.c
 * @brief   Error Handling Unit – implementation.
 *
 * Monitors ADC validity.  On out-of-range readings the motor is
 * stopped immediately.  No advanced diagnostics are implemented.
 *
 * Traceability: SWE-REQ-005, SWE-REQ-009, SWE-REQ-017, SWE-REQ-035,
 *               SWE-REQ-050
 * LLD Reference: SW-LLD-Error Handling Unit
 */

#include "error_handling.h"
#include "position_sensing.h"
#include "motor_control.h"
#include "config_calibration.h"

/* ---------------------------------------------------------------------------
 * Module-level state
 * -------------------------------------------------------------------------*/
static bool s_adc_error = false;

/* ---------------------------------------------------------------------------
 * Public API
 * -------------------------------------------------------------------------*/

void ErrHandler_Init(void)
{
    s_adc_error = false;
}

void ErrHandler_Update(void)
{
    if (!PosSense_IsAdcValid())
    {
        /* ADC out of range – stop motor immediately (SWE-REQ-005). */
        if (Motor_IsRunning())
        {
            Motor_Stop();
        }
        s_adc_error = true;
    }
    else
    {
        s_adc_error = false;
    }
}

bool ErrHandler_IsAdcError(void)
{
    return s_adc_error;
}
