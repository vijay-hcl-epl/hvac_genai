/**
 * @file    hal_layer.c
 * @brief   Hardware Abstraction Layer – implementation
 *
 * Wraps STM32 HAL BSP peripherals for the HVAC flap actuator.
 *
 * Traceability: SWE-REQ-007, SWE-REQ-008, SWE-REQ-012
 * LLD Reference: SW-LLD-Hardware Abstraction Layer (HAL)
 */

#include "hal_layer.h"
#include "main.h"
#include <string.h>

/* ---------------------------------------------------------------------------
 * External peripheral handles (owned by main.c / CubeMX)
 * -----------------------------------------------------------------------*/
extern ADC_HandleTypeDef  hadc1;
extern TIM_HandleTypeDef  htim3;
extern UART_HandleTypeDef huart2;

/* ---------------------------------------------------------------------------
 * Position-LED pin mapping  (PC0 .. PC5)
 * -----------------------------------------------------------------------*/
typedef struct
{
    GPIO_TypeDef *port;
    uint16_t      pin;
} GpioPin_t;

static const GpioPin_t posLedPins[HAL_FLAP_POSITION_COUNT] =
{
    { GPIOC, GPIO_PIN_0 },   /* Position 0 – fully closed  */
    { GPIOC, GPIO_PIN_1 },   /* Position 1                 */
    { GPIOC, GPIO_PIN_2 },   /* Position 2                 */
    { GPIOC, GPIO_PIN_3 },   /* Position 3                 */
    { GPIOC, GPIO_PIN_4 },   /* Position 4                 */
    { GPIOC, GPIO_PIN_5 }    /* Position 5 – fully open    */
};

/* ---------------------------------------------------------------------------
 * Motor direction pin mapping  (PB0 = IN1, PB1 = IN2)
 * -----------------------------------------------------------------------*/
#define MOTOR_IN1_PORT  GPIOB
#define MOTOR_IN1_PIN   GPIO_PIN_0
#define MOTOR_IN2_PORT  GPIOB
#define MOTOR_IN2_PIN   GPIO_PIN_1

/* ---------------------------------------------------------------------------
 * Power / status LED  (PC13)
 * -----------------------------------------------------------------------*/
#define POWER_LED_PORT  GPIOC
#define POWER_LED_PIN   GPIO_PIN_13

/* ---------------------------------------------------------------------------
 * UART receive state
 * -----------------------------------------------------------------------*/
static volatile uint8_t uart_rx_byte  = 0U;
static volatile uint8_t uart_rx_ready = 0U;

/* ========================================================================= */
/*  Initialisation                                                           */
/* ========================================================================= */

void HAL_Layer_Init(void)
{
    /* Ensure motor is stopped (direction pins LOW) */
    HAL_GPIO_WritePin(MOTOR_IN1_PORT, MOTOR_IN1_PIN, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(MOTOR_IN2_PORT, MOTOR_IN2_PIN, GPIO_PIN_RESET);

    /* Start PWM on TIM3 CH1 – duty will be controlled via SetSpeed */
    (void)HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);

    /* Set initial PWM duty to 0 (motor off) */
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, 0U);

    /* Start first UART receive (interrupt-driven, 1 byte) */
    HAL_Layer_UART_StartReceive();
}

/* ========================================================================= */
/*  ADC                                                                      */
/* ========================================================================= */

uint16_t HAL_Layer_ADC_Read(void)
{
    HAL_StatusTypeDef status;

    status = HAL_ADC_Start(&hadc1);
    if (status != HAL_OK)
    {
        return HAL_ADC_INVALID;
    }

    status = HAL_ADC_PollForConversion(&hadc1, 10U);  /* 10 ms timeout */
    if (status != HAL_OK)
    {
        (void)HAL_ADC_Stop(&hadc1);
        return HAL_ADC_INVALID;
    }

    uint16_t value = (uint16_t)HAL_ADC_GetValue(&hadc1);
    (void)HAL_ADC_Stop(&hadc1);

    return value;
}

/* ========================================================================= */
/*  Motor control                                                            */
/* ========================================================================= */

void HAL_Layer_Motor_SetDirection(HalMotorDir_t dir)
{
    switch (dir)
    {
        case HAL_MOTOR_CW:
            HAL_GPIO_WritePin(MOTOR_IN1_PORT, MOTOR_IN1_PIN, GPIO_PIN_SET);
            HAL_GPIO_WritePin(MOTOR_IN2_PORT, MOTOR_IN2_PIN, GPIO_PIN_RESET);
            break;

        case HAL_MOTOR_CCW:
            HAL_GPIO_WritePin(MOTOR_IN1_PORT, MOTOR_IN1_PIN, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(MOTOR_IN2_PORT, MOTOR_IN2_PIN, GPIO_PIN_SET);
            break;

        case HAL_MOTOR_STOP:
        default:
            HAL_GPIO_WritePin(MOTOR_IN1_PORT, MOTOR_IN1_PIN, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(MOTOR_IN2_PORT, MOTOR_IN2_PIN, GPIO_PIN_RESET);
            break;
    }
}

void HAL_Layer_Motor_SetSpeed(uint16_t duty)
{
    if (duty > 1000U)
    {
        duty = 1000U;
    }
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, (uint32_t)duty);
}

/* ========================================================================= */
/*  LEDs                                                                     */
/* ========================================================================= */

void HAL_Layer_LED_SetPower(uint8_t on)
{
    HAL_GPIO_WritePin(POWER_LED_PORT, POWER_LED_PIN,
                      (on != 0U) ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void HAL_Layer_LED_AllPositionOff(void)
{
    uint8_t i;
    for (i = 0U; i < HAL_FLAP_POSITION_COUNT; i++)
    {
        HAL_GPIO_WritePin(posLedPins[i].port, posLedPins[i].pin,
                          GPIO_PIN_RESET);
    }
}

void HAL_Layer_LED_SetPosition(uint8_t pos)
{
    HAL_Layer_LED_AllPositionOff();

    if (pos < HAL_FLAP_POSITION_COUNT)
    {
        HAL_GPIO_WritePin(posLedPins[pos].port, posLedPins[pos].pin,
                          GPIO_PIN_SET);
    }
}

/* ========================================================================= */
/*  UART                                                                     */
/* ========================================================================= */

void HAL_Layer_UART_StartReceive(void)
{
    uart_rx_ready = 0U;
    (void)HAL_UART_Receive_IT(&huart2, (uint8_t *)&uart_rx_byte, 1U);
}

uint8_t HAL_Layer_UART_IsRxReady(void)
{
    return uart_rx_ready;
}

uint8_t HAL_Layer_UART_GetByte(void)
{
    uart_rx_ready = 0U;
    return (uint8_t)uart_rx_byte;
}

void HAL_Layer_UART_Transmit(const char *str)
{
    if (str != NULL)
    {
        uint16_t len = (uint16_t)strlen(str);
        (void)HAL_UART_Transmit(&huart2, (const uint8_t *)str, len, 100U);
    }
}

void HAL_Layer_UART_RxCallback(void)
{
    uart_rx_ready = 1U;
}
