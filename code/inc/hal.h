/*****************************************************************************
 * @file    hal.h
 * @brief   Hardware Abstraction Layer (HAL) - Public Interface
 *
 * Provides abstraction for ADC, GPIO, PWM, UART, and LED peripherals.
 *
 * Architecture Reference: Hardware Abstraction Layer (HAL)
 * SWE Traceability:
 *   SWE-REQ-002, SWE-REQ-004, SWE-REQ-005, SWE-REQ-006, SWE-REQ-007,
 *   SWE-REQ-008, SWE-REQ-009, SWE-REQ-011, SWE-REQ-012, SWE-REQ-014,
 *   SWE-REQ-015, SWE-REQ-022, SWE-REQ-023, SWE-REQ-024, SWE-REQ-026,
 *   SWE-REQ-029, SWE-REQ-030, SWE-REQ-034
 * LLD Reference: SW-LLD-Hardware Abstraction Layer (HAL)
 *****************************************************************************/
#ifndef HAL_H
#define HAL_H

#include <stdint.h>
#include <stdbool.h>

/*---------------------------------------------------------------------------
 * Constants
 *---------------------------------------------------------------------------*/

/** Number of supported flap positions (SWE-REQ-023, SWE-REQ-030) */
#define HAL_FLAP_POSITION_COUNT   5U

/** ADC value indicating out-of-range (SWE-REQ-030) */
#define HAL_ADC_MAX_VALUE         1023U

/** Invalid flap position sentinel */
#define HAL_FLAP_POS_INVALID      0xFFU

/** Motor direction values (SWE-REQ-034) */
typedef enum {
    HAL_MOTOR_DIR_STOP = 0,     /**< Motor stopped */
    HAL_MOTOR_DIR_CW,           /**< Clockwise rotation */
    HAL_MOTOR_DIR_CCW           /**< Counter-clockwise rotation */
} Hal_MotorDir_t;

/** LED identifiers (SWE-REQ-008, SWE-REQ-024) */
typedef enum {
    HAL_LED_POWER = 0,          /**< Power/status LED */
    HAL_LED_POS_0,              /**< Green LED for position 0 */
    HAL_LED_POS_1,              /**< Green LED for position 1 */
    HAL_LED_POS_2,              /**< Green LED for position 2 */
    HAL_LED_POS_3,              /**< Green LED for position 3 */
    HAL_LED_POS_4,              /**< Green LED for position 4 */
    HAL_LED_COUNT               /**< Total LED count */
} Hal_LedId_t;

/*---------------------------------------------------------------------------
 * ADC calibration table (SWE-REQ-005, SWE-REQ-023, SWE-REQ-030)
 * Fixed ranges - no dynamic calibration.
 * Each entry: { adc_min, adc_max } for the corresponding flap position.
 *---------------------------------------------------------------------------*/
typedef struct {
    uint16_t adc_min;
    uint16_t adc_max;
} Hal_AdcRange_t;

/*---------------------------------------------------------------------------
 * Public API
 *---------------------------------------------------------------------------*/

/**
 * @brief Initialize all peripherals: ADC, UART, GPIO, PWM.
 *        Motor is deactivated after init. Power LED is turned ON.
 *        Current flap position is read from potentiometer.
 *        Green LEDs are updated to reflect the detected position.
 *
 * SWE-REQ-004, SWE-REQ-011, SWE-REQ-014, SWE-REQ-015, SWE-REQ-029
 */
void HAL_Init(void);

/**
 * @brief Read the current ADC value from the potentiometer channel.
 * SWE-REQ-002, SWE-REQ-006, SWE-REQ-022
 * @return Raw ADC value (0..HAL_ADC_MAX_VALUE).
 */
uint16_t HAL_ADC_Read(void);

/**
 * @brief Map a raw ADC value to a logical flap position.
 * SWE-REQ-023, SWE-REQ-030
 * @param[in] adc_value  Raw ADC reading.
 * @return Logical flap position (0..HAL_FLAP_POSITION_COUNT-1),
 *         or HAL_FLAP_POS_INVALID if out of range.
 */
uint8_t HAL_ADC_MapToPosition(uint16_t adc_value);

/**
 * @brief Check whether an ADC value is within the valid expected range.
 * SWE-REQ-030
 * @param[in] adc_value  Raw ADC reading.
 * @return true if within any valid position range, false otherwise.
 */
bool HAL_ADC_IsInRange(uint16_t adc_value);

/**
 * @brief Set the motor direction via GPIO pins.
 * SWE-REQ-034
 * @param[in] dir  Desired motor direction.
 */
void HAL_Motor_SetDirection(Hal_MotorDir_t dir);

/**
 * @brief Turn a specific LED ON or OFF.
 * SWE-REQ-008, SWE-REQ-024
 * @param[in] led_id  LED identifier.
 * @param[in] on      true = ON, false = OFF.
 */
void HAL_LED_Set(Hal_LedId_t led_id, bool on);

/**
 * @brief Update the green position LEDs so that only the LED
 *        corresponding to the given position is ON.
 * SWE-REQ-012, SWE-REQ-015
 * @param[in] position  Logical flap position (0..HAL_FLAP_POSITION_COUNT-1).
 *                      If HAL_FLAP_POS_INVALID, all green LEDs are turned OFF.
 */
void HAL_LED_UpdatePosition(uint8_t position);

/**
 * @brief Check if a UART byte has been received.
 * SWE-REQ-007, SWE-REQ-009, SWE-REQ-026
 * @return true if data is available, false otherwise.
 */
bool HAL_UART_DataAvailable(void);

/**
 * @brief Read a single byte from the UART receive buffer.
 * SWE-REQ-007, SWE-REQ-026
 * @return Received byte.
 */
uint8_t HAL_UART_ReadByte(void);

#endif /* HAL_H */
