/*****************************************************************************
 * @file    hal.c
 * @brief   Hardware Abstraction Layer (HAL) - Implementation
 *
 * Architecture Reference: Hardware Abstraction Layer (HAL)
 * SWE Traceability:
 *   SWE-REQ-002, SWE-REQ-004, SWE-REQ-005, SWE-REQ-006, SWE-REQ-007,
 *   SWE-REQ-008, SWE-REQ-009, SWE-REQ-011, SWE-REQ-012, SWE-REQ-014,
 *   SWE-REQ-015, SWE-REQ-022, SWE-REQ-023, SWE-REQ-024, SWE-REQ-026,
 *   SWE-REQ-029, SWE-REQ-030, SWE-REQ-034
 * LLD Reference: SW-LLD-Hardware Abstraction Layer (HAL)
 *****************************************************************************/

#include "hal.h"

/*---------------------------------------------------------------------------
 * Fixed ADC calibration table (SWE-REQ-005, SWE-REQ-023, SWE-REQ-030)
 * No dynamic calibration is supported.
 *---------------------------------------------------------------------------*/
static const Hal_AdcRange_t g_adc_ranges[HAL_FLAP_POSITION_COUNT] = {
    {   0U, 199U },   /* Position 0 */
    { 200U, 399U },   /* Position 1 */
    { 400U, 599U },   /* Position 2 */
    { 600U, 799U },   /* Position 3 */
    { 800U, 1023U }   /* Position 4 */
};

/*---------------------------------------------------------------------------
 * Stub hardware-register access helpers
 * NOTE: These stubs represent direct register access on the target MCU.
 *       They shall be replaced with real register addresses during
 *       integration.
 *---------------------------------------------------------------------------*/

/** Stub: configure ADC peripheral */
static void hw_adc_init(void)
{
    /* Target-specific ADC peripheral configuration */
}

/** Stub: configure UART peripheral (SWE-REQ-026 - local only, no CAN/LIN) */
static void hw_uart_init(void)
{
    /* Target-specific UART peripheral configuration */
}

/** Stub: configure GPIO pins for motor and LEDs */
static void hw_gpio_init(void)
{
    /* Target-specific GPIO configuration */
}

/** Stub: configure PWM for motor speed control */
static void hw_pwm_init(void)
{
    /* Target-specific PWM configuration */
}

/** Stub: read raw ADC value from potentiometer channel */
static uint16_t hw_adc_read_channel(void)
{
    /* Target-specific ADC channel read */
    return 0U;
}

/** Stub: set motor direction GPIO pins */
static void hw_motor_set_gpio(Hal_MotorDir_t dir)
{
    (void)dir;
    /* Target-specific GPIO register writes */
}

/** Stub: set LED GPIO pin */
static void hw_led_set_gpio(Hal_LedId_t led_id, bool on)
{
    (void)led_id;
    (void)on;
    /* Target-specific GPIO register write */
}

/** Stub: check UART data available flag */
static bool hw_uart_rx_available(void)
{
    /* Target-specific UART status register check */
    return false;
}

/** Stub: read one byte from UART data register */
static uint8_t hw_uart_rx_byte(void)
{
    /* Target-specific UART data register read */
    return 0U;
}

/*---------------------------------------------------------------------------
 * Public API Implementation
 *---------------------------------------------------------------------------*/

/* SWE-REQ-004, SWE-REQ-011, SWE-REQ-014, SWE-REQ-015, SWE-REQ-029 */
void HAL_Init(void)
{
    uint16_t adc_val;
    uint8_t  pos;

    /* Initialize all peripherals (SWE-REQ-014) */
    hw_adc_init();
    hw_uart_init();
    hw_gpio_init();
    hw_pwm_init();

    /* Ensure motor is OFF at power-up (SWE-REQ-029) */
    HAL_Motor_SetDirection(HAL_MOTOR_DIR_STOP);

    /* Turn ON power/status LED (SWE-REQ-011, SWE-REQ-024) */
    HAL_LED_Set(HAL_LED_POWER, true);

    /* Read potentiometer to determine initial flap position (SWE-REQ-004) */
    adc_val = HAL_ADC_Read();
    pos     = HAL_ADC_MapToPosition(adc_val);

    /* Update green LEDs at power-up (SWE-REQ-015) */
    HAL_LED_UpdatePosition(pos);
}

/* SWE-REQ-002, SWE-REQ-006, SWE-REQ-022 */
uint16_t HAL_ADC_Read(void)
{
    return hw_adc_read_channel();
}

/* SWE-REQ-023, SWE-REQ-030 */
uint8_t HAL_ADC_MapToPosition(uint16_t adc_value)
{
    uint8_t i;

    for (i = 0U; i < HAL_FLAP_POSITION_COUNT; i++)
    {
        if ((adc_value >= g_adc_ranges[i].adc_min) &&
            (adc_value <= g_adc_ranges[i].adc_max))
        {
            return i;
        }
    }

    /* Out of range (SWE-REQ-030) */
    return HAL_FLAP_POS_INVALID;
}

/* SWE-REQ-030 */
bool HAL_ADC_IsInRange(uint16_t adc_value)
{
    return (HAL_ADC_MapToPosition(adc_value) != HAL_FLAP_POS_INVALID);
}

/* SWE-REQ-034 */
void HAL_Motor_SetDirection(Hal_MotorDir_t dir)
{
    hw_motor_set_gpio(dir);
}

/* SWE-REQ-008, SWE-REQ-024 */
void HAL_LED_Set(Hal_LedId_t led_id, bool on)
{
    if (led_id < HAL_LED_COUNT)
    {
        hw_led_set_gpio(led_id, on);
    }
}

/* SWE-REQ-012, SWE-REQ-015 */
void HAL_LED_UpdatePosition(uint8_t position)
{
    uint8_t i;

    /* Turn OFF all green position LEDs first */
    for (i = 0U; i < HAL_FLAP_POSITION_COUNT; i++)
    {
        HAL_LED_Set((Hal_LedId_t)((uint8_t)HAL_LED_POS_0 + i), false);
    }

    /* Turn ON only the LED for the given position, if valid */
    if (position < HAL_FLAP_POSITION_COUNT)
    {
        HAL_LED_Set((Hal_LedId_t)((uint8_t)HAL_LED_POS_0 + position), true);
    }
}

/* SWE-REQ-007, SWE-REQ-009, SWE-REQ-026 */
bool HAL_UART_DataAvailable(void)
{
    return hw_uart_rx_available();
}

/* SWE-REQ-007, SWE-REQ-026 */
uint8_t HAL_UART_ReadByte(void)
{
    return hw_uart_rx_byte();
}
