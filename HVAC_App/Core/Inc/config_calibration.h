/**
 * @file    config_calibration.h
 * @brief   Configuration & Calibration Unit – fixed parameters for HVAC flap actuator.
 *
 * Provides compile-time constants for ADC position ranges, valid command set,
 * GPIO mappings, and system limits.  No dynamic calibration.
 *
 * Traceability: SWE-REQ-012, SWE-REQ-013, SWE-REQ-034, SWE-REQ-046
 * LLD Reference: SW-LLD-Configuration & Calibration Unit
 */

#ifndef CONFIG_CALIBRATION_H
#define CONFIG_CALIBRATION_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>
#include "stm32f4xx_hal.h"

/* ---------------------------------------------------------------------------
 * Flap position definitions
 * -------------------------------------------------------------------------*/

/** Total number of discrete flap positions (0 .. NUM_FLAP_POSITIONS-1). */
#define NUM_FLAP_POSITIONS   6U

/** Minimum valid UART command value. */
#define CMD_MIN_POSITION     0U

/** Maximum valid UART command value. */
#define CMD_MAX_POSITION     (NUM_FLAP_POSITIONS - 1U)

/* ---------------------------------------------------------------------------
 * ADC range table  (12-bit ADC, 0 – 4095)
 *
 * Each position is defined by [adc_min, adc_max] inclusive.
 * Ranges must be non-overlapping and ordered ascending with position index.
 * -------------------------------------------------------------------------*/

typedef struct
{
    uint16_t adc_min;
    uint16_t adc_max;
} FlapPosRange_t;

/** Lookup table: index == logical position, value == ADC range. */
extern const FlapPosRange_t g_flap_ranges[NUM_FLAP_POSITIONS];

/** Overall valid ADC band – values outside trigger an error stop. */
#define ADC_VALID_MIN        0U
#define ADC_VALID_MAX        4095U

/** ADC midpoint helper – returns the nominal centre ADC value for a position. */
uint16_t Config_GetPositionMidpoint(uint8_t position);

/* ---------------------------------------------------------------------------
 * Position-sensing hysteresis
 * -------------------------------------------------------------------------*/

/** Dead-band applied around a range boundary to avoid jitter (ADC counts). */
#define POSITION_HYSTERESIS  30U

/* ---------------------------------------------------------------------------
 * Motor-control GPIO mapping  (L298N H-bridge)
 *
 * IN1 = PB0,  IN2 = PB1   → direction
 * ENA = PC6 / TIM3_CH1    → PWM speed
 * -------------------------------------------------------------------------*/

#define MOTOR_IN1_PORT       GPIOB
#define MOTOR_IN1_PIN        GPIO_PIN_0
#define MOTOR_IN2_PORT       GPIOB
#define MOTOR_IN2_PIN        GPIO_PIN_1

/* PWM duty for motor run (0 – 999, period = 999). */
#define MOTOR_PWM_DUTY_RUN   800U
#define MOTOR_PWM_DUTY_STOP  0U
#define MOTOR_PWM_CHANNEL    TIM_CHANNEL_1

/* ---------------------------------------------------------------------------
 * LED GPIO mapping
 *
 * Power / status LED : PD12  (green onboard LED)
 * Position LEDs 0-5  : PC0 – PC5
 * -------------------------------------------------------------------------*/

#define STATUS_LED_PORT      GPIOD
#define STATUS_LED_PIN       GPIO_PIN_12

typedef struct
{
    GPIO_TypeDef *port;
    uint16_t      pin;
} LedGpioMap_t;

/** Position LED mapping table (index == flap position). */
extern const LedGpioMap_t g_position_leds[NUM_FLAP_POSITIONS];

/* ---------------------------------------------------------------------------
 * UART configuration
 * -------------------------------------------------------------------------*/

/** Receive buffer size for single-byte command reception. */
#define UART_RX_BUF_SIZE     1U

/** ASCII offset: commands arrive as ASCII '0' – '5'. */
#define CMD_ASCII_OFFSET     '0'

/* ---------------------------------------------------------------------------
 * Timing helpers  (approximate, based on SysTick @ 1 ms)
 * -------------------------------------------------------------------------*/

/** Polling interval for the main application task (ms). */
#define APP_TASK_PERIOD_MS   10U

#ifdef __cplusplus
}
#endif

#endif /* CONFIG_CALIBRATION_H */
