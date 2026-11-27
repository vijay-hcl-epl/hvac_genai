/**
 * @file control_logic.c
 * @brief Control Logic software unit - implementation
 *
 * Traceability:
 *   SWE-REQ-002 (TX_aIH5oOo5EfG9GrPeukoMzQ)
 *   SWE-REQ-003 (TX_aFbyAOo5EfG9GrPeukoMzQ)
 *   SWE-REQ-007 (TX_aMs3oOo5EfG9GrPeukoMzQ)
 *   SWE-REQ-009 (TX_aM5E4Oo5EfG9GrPeukoMzQ)
 * Architecture: Control Logic
 * LLD: SW-LLD-Control Logic (TX_HDauEOpDEfG9GrPeukoMzQ)
 */

#include "control_logic.h"
#include "input_handler.h"
#include "sensor_acquisition.h"
#include "actuator_driver.h"
#include "status_indicator.h"

/* ---------------------------------------------------------------------------
 * Internal data (LLD §2)
 * -------------------------------------------------------------------------*/

/** Target flap position requested by the last valid command. */
static uint8_t target_position = 0U;

/** Initialisation status – motor must stay off until true (SWE-REQ-009). */
static bool    initialised = false;

/* ---------------------------------------------------------------------------
 * Public API
 * -------------------------------------------------------------------------*/

void ControlLogic_Init(void)
{
    target_position = 0U;

    /* SWE-REQ-009: motor control output remains off until init complete. */
    ActuatorDriver_Stop();

    initialised = true;
}

void ControlLogic_Run(void)
{
    uint16_t current_position_adc;
    uint8_t  current_position;
    bool     sensor_valid;

    if (!initialised)
    {
        /* SWE-REQ-009: do not operate before initialisation. */
        return;
    }

    /* --- Acquire sensor data (interface to Sensor Acquisition) --- */
    sensor_valid = SensorAcquisition_Read(&current_position_adc);

    current_position = SensorAcquisition_GetFlapPosition();

    /* SWE-REQ-011 (delegated): if sensor invalid, stop motor. */
    if (!sensor_valid)
    {
        ActuatorDriver_Stop();
        StatusIndicator_Update(current_position, false);
        return;
    }

    /* --- Check for new command from Input Handler --- */
    if (InputHandler_IsCommandPending())
    {
        uint8_t requested = InputHandler_GetTargetPosition();

        /* SWE-REQ-002: move flap only after validating command. */
        target_position = requested;
    }

    /* --- Sequence actuator actions --- */
    if (current_position == target_position)
    {
        /* SWE-REQ-003: stop motor when target reached. */
        ActuatorDriver_Stop();
    }
    else if (current_position < target_position)
    {
        ActuatorDriver_DriveForward();
    }
    else
    {
        ActuatorDriver_DriveReverse();
    }

    /* --- Update status indicator --- */
    StatusIndicator_Update(current_position, true);
}

bool ControlLogic_IsInitialised(void)
{
    return initialised;
}
