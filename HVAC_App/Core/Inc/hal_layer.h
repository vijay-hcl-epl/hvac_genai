/**
 * @file    hal_layer.h
 * @brief   Hardware Abstraction Layer for HVAC Flap Actuator
 *
 * Provides portable APIs for ADC, UART, GPIO (motor direction, LEDs),
 * and PWM (motor enable) using the existing STM32 HAL BSP.
 *
 * Traceability: SWE-REQ-007, SWE-REQ-008, SWE-REQ-012
 * LLD Reference: SW-LLD-Hardware Abstraction Layer (HAL)
 */

#ifndef HAL_LAYER_H
#define HAL_LAYER_H

#ifdef __cplusplus
extern "C" {
#endif

#include <stdint.h>

/* ---------------------------------------------------------------------------
 * Constants
 * -----------------------------------------------------------------------*/

/** Number of supported flap positions (0..5). */
#define HAL_FLAP_POSITION_COUNT  (6U)

/** ADC value indicating an invalid / out-of-range reading. */
#define HAL_ADC_INVALID          (0xFFFFU)

/* ---------------------------------------------------------------------------
 * Motor direction enumeration
 * -----------------------------------------------------------------------*/
typedef enum
{
    HAL_MOTOR_STOP = 0U,   /**< Both direction pins LOW  – motor coast */
    HAL_MOTOR_CW,          /**< Clockwise rotation        */
    HAL_MOTOR_CCW           /**< Counter-clockwise rotation */
} HalMotorDir_t;

/* ---------------------------------------------------------------------------
 * Initialisation
 * -----------------------------------------------------------------------*/

/**
 * @brief  Initialise application-level HAL resources.
 *
 * Starts TIM3 PWM output, ensures motor direction pins are LOW,
 * and prepares UART receive.
 * Must be called once after all MX_xxx_Init() calls.
 */
void HAL_Layer_Init(void);

/* ---------------------------------------------------------------------------
 * ADC – Potentiometer
 * -----------------------------------------------------------------------*/

/**
 * @brief  Read the potentiometer ADC value (blocking, single conversion).
 * @return 12-bit ADC result [0..4095] or HAL_ADC_INVALID on error.
 */
uint16_t HAL_Layer_ADC_Read(void);

/* ---------------------------------------------------------------------------
 * Motor control
 * -----------------------------------------------------------------------*/

/**
 * @brief  Set the motor direction via GPIO.
 * @param  dir  Desired direction (STOP / CW / CCW).
 */
void HAL_Layer_Motor_SetDirection(HalMotorDir_t dir);

/**
 * @brief  Set the PWM duty cycle for motor speed.
 * @param  duty  Duty cycle 0..1000 (maps to TIM3 CCR1).
 */
void HAL_Layer_Motor_SetSpeed(uint16_t duty);

/* ---------------------------------------------------------------------------
 * LED control
 * -----------------------------------------------------------------------*/

/**
 * @brief  Turn the power / status LED ON or OFF.
 * @param  on  1 = ON, 0 = OFF.
 */
void HAL_Layer_LED_SetPower(uint8_t on);

/**
 * @brief  Light only the position LED for the given position.
 *
 * All six position LEDs (PC0..PC5) are turned OFF first,
 * then the LED matching @p pos is turned ON.
 *
 * @param  pos  Flap position index [0..5].  Values >= 6 turn all OFF.
 */
void HAL_Layer_LED_SetPosition(uint8_t pos);

/**
 * @brief  Turn all position LEDs OFF.
 */
void HAL_Layer_LED_AllPositionOff(void);

/* ---------------------------------------------------------------------------
 * UART
 * -----------------------------------------------------------------------*/

/**
 * @brief  Start / restart a 1-byte non-blocking UART receive.
 */
void HAL_Layer_UART_StartReceive(void);

/**
 * @brief  Check whether a new UART byte has been received.
 * @return 1 if a byte is available, 0 otherwise.
 */
uint8_t HAL_Layer_UART_IsRxReady(void);

/**
 * @brief  Return the last received UART byte and clear the ready flag.
 * @return The received byte.
 */
uint8_t HAL_Layer_UART_GetByte(void);

/**
 * @brief  Transmit a null-terminated string over UART (blocking).
 * @param  str  Pointer to the string.
 */
void HAL_Layer_UART_Transmit(const char *str);

/**
 * @brief  UART Rx-complete callback – to be called from HAL_UART_RxCpltCallback.
 */
void HAL_Layer_UART_RxCallback(void);

#ifdef __cplusplus
}
#endif

#endif /* HAL_LAYER_H */
