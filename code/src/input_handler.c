/**
 * @file input_handler.c
 * @brief Input Handler software unit - implementation
 *
 * Traceability:
 *   SWE-REQ-001 (TX_aNKKoOo5EfG9GrPeukoMzQ)
 *   SWE-REQ-006 (TX_YRwN4Oo5EfG9GrPeukoMzQ)
 *   SWE-REQ-007 (TX_aMs3oOo5EfG9GrPeukoMzQ)
 *   SWE-REQ-010 (TX_aOQW0eo5EfG9GrPeukoMzQ)
 * Architecture: Input Handler
 * LLD: SW-LLD-Input Handler (TX_HDu3IOpDEfG9GrPeukoMzQ)
 */

#include "input_handler.h"

/* ---------------------------------------------------------------------------
 * Internal data (LLD §2)
 * -------------------------------------------------------------------------*/

/** Allowed discrete flap positions loaded from configuration. */
static uint8_t allowed_positions[INPUT_HANDLER_MAX_POSITIONS];

/** Number of currently configured allowed positions. */
static uint8_t num_allowed_positions = 0U;

/** Validation status flag – true when last command was valid. */
static bool    validation_status = false;

/** Buffered target position from last valid command. */
static uint8_t command_target_position = 0U;

/** Flag indicating a validated command is pending. */
static bool    command_pending = false;

/* ---------------------------------------------------------------------------
 * Private helpers
 * -------------------------------------------------------------------------*/

/**
 * @brief Log an invalid command (SWE-REQ-006).
 *
 * Stub – actual logging mechanism is not specified by requirements.
 */
static void LogInvalidCommand(uint8_t cmd)
{
    /* Intentionally empty – logging target not specified. */
    (void)cmd;
}

/**
 * @brief Check whether a position is in the allowed set (SWE-REQ-007).
 */
static bool IsPositionAllowed(uint8_t position)
{
    uint8_t i;
    for (i = 0U; i < num_allowed_positions; i++)
    {
        if (allowed_positions[i] == position)
        {
            return true;
        }
    }
    return false;
}

/* ---------------------------------------------------------------------------
 * Public API
 * -------------------------------------------------------------------------*/

void InputHandler_Init(void)
{
    uint8_t i;

    /*
     * Load default discrete flap positions from configuration data.
     * Configuration source is not specified; use a compile-time default set.
     * Positions: 0 (closed), 1 (25 %), 2 (50 %), 3 (75 %), 4 (fully open).
     */
    static const uint8_t default_positions[] = { 0U, 1U, 2U, 3U, 4U };
    num_allowed_positions = (uint8_t)(sizeof(default_positions) / sizeof(default_positions[0]));

    for (i = 0U; i < num_allowed_positions; i++)
    {
        allowed_positions[i] = default_positions[i];
    }

    validation_status       = false;
    command_target_position = 0U;
    command_pending         = false;
}

InputHandler_Status_t InputHandler_ProcessCommand(uint8_t raw_command)
{
    InputHandler_Status_t status;

    /* SWE-REQ-007: accept only discrete positions defined in config. */
    if (IsPositionAllowed(raw_command))
    {
        /* SWE-REQ-001: forward validated command to control logic. */
        command_target_position = raw_command;
        command_pending         = true;
        validation_status       = true;
        status = INPUT_OK;
    }
    else
    {
        /* SWE-REQ-006: safely ignore and log invalid command. */
        LogInvalidCommand(raw_command);
        validation_status = false;
        status = INPUT_ERR_INVALID;
    }

    return status;
}

bool InputHandler_IsCommandPending(void)
{
    return command_pending;
}

uint8_t InputHandler_GetTargetPosition(void)
{
    /* Clear pending flag on read so each command is consumed once. */
    command_pending = false;
    return command_target_position;
}
