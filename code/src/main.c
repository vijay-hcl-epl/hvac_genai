/**
 * @file main.c
 * @brief Application entry point
 *
 * Initialises all software units and runs the main control loop.
 *
 * Traceability:
 *   SWE-REQ-009 (TX_aM5E4Oo5EfG9GrPeukoMzQ) - peripheral initialisation
 * Architecture: Layered Architecture (SW-ARCH-001, TX_PasCYOpAEfG9GrPeukoMzQ)
 */

#include "input_handler.h"
#include "control_logic.h"
#include "sensor_acquisition.h"
#include "actuator_driver.h"
#include "status_indicator.h"

/**
 * @brief Application entry point.
 *
 * Initialises all required peripherals / software units during power-up
 * (SWE-REQ-009) and enters the main loop.
 *
 * @return int  Does not return under normal operation.
 */
int main(void)
{
    /* ----- Initialisation phase (SWE-REQ-009) ----- */
    SensorAcquisition_Init();
    ActuatorDriver_Init();       /* Motor output stays off until init done. */
    StatusIndicator_Init();
    InputHandler_Init();
    ControlLogic_Init();         /* Marks system as initialised.            */

    /* ----- Main loop ----- */
    for (;;)
    {
        /* Execute one control cycle per iteration. */
        ControlLogic_Run();
    }

    return 0;
}
