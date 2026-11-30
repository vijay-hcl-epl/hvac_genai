/**
 * @file    app_logic.c
 * @brief   Application Logic Unit implementation
 *
 * SWE Traceability: SWE-REQ-003, SWE-REQ-005, SWE-REQ-009,
 *                   SWE-REQ-016, SWE-REQ-023, SWE-REQ-027
 * LLD Reference:    SW-LLD-Application Logic Unit
 */

#include "app_logic.h"
#include "input_handler.h"
#include "position_sensing.h"
#include "motor_control.h"
#include "led_control.h"

/* ---------------------------------------------------------------------------
 * Module-level variables
 * --------------------------------------------------------------------------- */
static AppState_t s_state;
static uint8_t    s_targetPosition;

/* ---------------------------------------------------------------------------
 * Public API
 * --------------------------------------------------------------------------- */

void AppLogic_Init(void)
{
    s_state = APP_STATE_IDLE;

    /* Determine the current flap position at startup */
    uint8_t currentPos = PositionSensing_GetPosition();

    if (PositionSensing_IsValid())
    {
        s_targetPosition = currentPos;
        LedControl_SetPosition(currentPos);
    }
    else
    {
        s_targetPosition = 0U;
        LedControl_AllPositionOff();
    }
}

void AppLogic_Process(void)
{
    /* --- 1. Sample current position --- */
    PositionSensing_Update();
    uint8_t currentPos  = PositionSensing_GetPosition();
    bool    posValid    = PositionSensing_IsValid();

    /* --- 2. Safety: stop motor if position invalid (SWE-REQ-013) --- */
    if (!posValid)
    {
        MotorControl_Stop();
        LedControl_AllPositionOff();
        s_state = APP_STATE_IDLE;
        return;
    }

    /* --- 3. Check for new user command --- */
    if (InputHandler_IsCommandAvailable())
    {
        uint8_t newTarget = InputHandler_GetCommand();
        if (newTarget < APP_LOGIC_NUM_POSITIONS)
        {
            s_targetPosition = newTarget;
        }
        /* else: out-of-range — already filtered by InputHandler,
         * but guard defensively */
    }

    /* --- 4. State-dependent processing --- */
    switch (s_state)
    {
        case APP_STATE_IDLE:
            /* Fall through to movement check */
            /* FALLTHROUGH */
        case APP_STATE_HOLDING:
            if (currentPos != s_targetPosition)
            {
                /* Determine direction */
                if (s_targetPosition > currentPos)
                {
                    MotorControl_Start(MOTOR_DIR_CW);
                }
                else
                {
                    MotorControl_Start(MOTOR_DIR_CCW);
                }
                s_state = APP_STATE_MOVING;
            }
            else
            {
                /* Already at target — make sure motor is off */
                if (MotorControl_IsRunning())
                {
                    MotorControl_Stop();
                }
                s_state = APP_STATE_HOLDING;
            }
            break;

        case APP_STATE_MOVING:
            if (currentPos == s_targetPosition)
            {
                /* Target reached — stop motor (SWE-REQ-031) */
                MotorControl_Stop();
                s_state = APP_STATE_HOLDING;
            }
            else
            {
                /* Still moving — verify direction is still correct */
                if (s_targetPosition > currentPos)
                {
                    if (MotorControl_GetDirection() != MOTOR_DIR_CW)
                    {
                        MotorControl_Start(MOTOR_DIR_CW);
                    }
                }
                else
                {
                    if (MotorControl_GetDirection() != MOTOR_DIR_CCW)
                    {
                        MotorControl_Start(MOTOR_DIR_CCW);
                    }
                }
            }
            break;

        default:
            /* Defensive: reset to idle */
            MotorControl_Stop();
            s_state = APP_STATE_IDLE;
            break;
    }

    /* --- 5. Update LEDs (SWE-REQ-016, SWE-REQ-029) --- */
    LedControl_SetPosition(currentPos);
}

AppState_t AppLogic_GetState(void)
{
    return s_state;
}

uint8_t AppLogic_GetTargetPosition(void)
{
    return s_targetPosition;
}
