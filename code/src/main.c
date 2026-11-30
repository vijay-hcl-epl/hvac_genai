/*****************************************************************************
 * @file    main.c
 * @brief   Main entry point for the HVAC Flap Control embedded application.
 *
 * Initializes the Application Layer and runs the main processing loop.
 *
 * Architecture Reference: Application Layer (top-level entry)
 * SWE Traceability:
 *   SWE-REQ-014 (peripheral init via APP_Init -> HAL_Init),
 *   SWE-REQ-033 (microcontroller routines orchestration)
 * LLD Reference: All units invoked through Application Layer API.
 *****************************************************************************/

#include "application.h"

/**
 * @brief Main entry point.
 *
 * Calls APP_Init for full system initialization (HAL + Control + Application),
 * then enters an infinite main loop calling APP_Run for periodic processing.
 *
 * @return Does not return under normal operation.
 */
int main(void)
{
    /* System initialization */
    APP_Init();

    /* Main processing loop */
    for (;;)
    {
        APP_Run();
    }

    /* Not reached */
    return 0;
}
