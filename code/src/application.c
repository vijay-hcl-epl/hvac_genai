/*****************************************************************************
 * @file    application.c
 * @brief   Application Layer - Implementation
 *
 * Architecture Reference: Application Layer
 * SWE Traceability:
 *   SWE-REQ-001, SWE-REQ-013, SWE-REQ-016, SWE-REQ-017, SWE-REQ-025,
 *   SWE-REQ-027, SWE-REQ-033
 * LLD Reference: SW-LLD-Application Layer
 *****************************************************************************/

#include "application.h"
#include "control.h"
#include "hal.h"

/*---------------------------------------------------------------------------
 * Internal State (LLD: command buffer, flap position, test mode)
 *---------------------------------------------------------------------------*/

/** Last received valid command (SWE-REQ-001, SWE-REQ-027) */
static uint8_t g_last_command;

/** Test mode flag (SWE-REQ-016, SWE-REQ-033) */
static bool g_test_mode;

/*---------------------------------------------------------------------------
 * Internal helpers
 *---------------------------------------------------------------------------*/

/**
 * @brief Validate and decode a received UART byte as a flap position command.
 *
 * SWE-REQ-013, SWE-REQ-017
 *
 * @param[in]  raw_byte  Received UART byte.
 * @param[out] position  Decoded position if valid.
 * @return true if the byte represents a valid position command.
 */
static bool app_decode_command(uint8_t raw_byte, uint8_t *position)
{
    /* Only ASCII '0'..'4' are valid position commands */
    if ((raw_byte >= (uint8_t)APP_CMD_POS_0) &&
        (raw_byte <= (uint8_t)APP_CMD_POS_MAX))
    {
        *position = raw_byte - (uint8_t)APP_CMD_POS_0;
        return true;
    }
    /* Invalid command (SWE-REQ-009, SWE-REQ-021) - ignored, no response */
    return false;
}

/*---------------------------------------------------------------------------
 * Public API Implementation
 *---------------------------------------------------------------------------*/

void APP_Init(void)
{
    g_last_command = 0U;
    g_test_mode    = false;

    /* Initialize lower layers */
    HAL_Init();
    CTRL_Init();
}

/* SWE-REQ-001, SWE-REQ-007, SWE-REQ-013, SWE-REQ-016, SWE-REQ-017,
 * SWE-REQ-025, SWE-REQ-027, SWE-REQ-033 */
void APP_Run(void)
{
    uint8_t rx_byte;
    uint8_t target_pos;

    /* Check for incoming UART data (SWE-REQ-025, SWE-REQ-007) */
    if (HAL_UART_DataAvailable())
    {
        rx_byte = HAL_UART_ReadByte();
        g_last_command = rx_byte;

        /* Decode and validate command (SWE-REQ-013, SWE-REQ-017) */
        if (app_decode_command(rx_byte, &target_pos))
        {
            /* Valid command: forward to control layer (SWE-REQ-027, SWE-REQ-001) */
            (void)CTRL_SetTargetPosition(target_pos);
        }
        /* else: invalid command - silently ignored (SWE-REQ-009, SWE-REQ-021) */
    }

    /* Periodic control update (SWE-REQ-019, SWE-REQ-033) */
    CTRL_Update();
}

uint8_t APP_GetCurrentPosition(void)
{
    return CTRL_GetCurrentPosition();
}

bool APP_IsError(void)
{
    return CTRL_IsError();
}
