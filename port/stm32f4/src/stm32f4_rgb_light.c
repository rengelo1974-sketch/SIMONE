/**
 * @file stm32f4_rgb_light.c
 * @brief HW-dependent (PORT) implementation of the RGB light for STM32F446RE.
 *
 * Configures GPIO pins in alternate-function mode and TIM4 in PWM mode 1 to
 * drive an RGB LED at 50 Hz. Each color channel maps to one capture/compare
 * channel of TIM4:
 *
 *  | Color | Pin | TIM4 channel | CMSR register |
 *  |-------|-----|-------------|---------------|
 *  | Red   | PB6 | CH1         | CCMR1 OC1M    |
 *  | Green | PB8 | CH3         | CCMR2 OC3M    |
 *  | Blue  | PB9 | CH4         | CCMR2 OC4M    |
 *
 * Clock: TIM4 is on APB1. With the default system clock configuration of the
 * MatrixMCU project the APB1 timer clock is 45 MHz.
 *
 *   PSC  = 44   → timer clock = 45 MHz / (44+1) = 1 MHz
 *   ARR  = 19999 → PWM period  = (19999+1) / 1 MHz = 20 ms → 50 Hz
 *
 * @author SDG2 - ETSIT UPM
 * @date 2025
 */

/* Includes ------------------------------------------------------------------*/
#include "stm32f4_rgb_light.h"
#include "rgb_colors.h"
#include <stddef.h>
#include "port_rgb_light.h"
#include "rgb_colors.h"

/* Private defines -----------------------------------------------------------*/

/** @brief PWM frequency in Hz. */
#define RGB_LIGHT_PWM_FREQ_HZ   50U

/**
 * @brief APB1 timer clock in Hz (45 MHz for the default MatrixMCU config).
 * Adjust if your system clock differs.
 */
#define APB1_TIMER_CLK_HZ       16000000UL

/** @brief Prescaler so that the timer counts at 1 MHz. */
#define TIM4_PSC                ((APB1_TIMER_CLK_HZ / 1000000UL) - 1U)  /* 44 */

/** @brief Auto-reload value for 50 Hz (period = ARR+1 timer ticks). */
#define TIM4_ARR                ((1000000UL / RGB_LIGHT_PWM_FREQ_HZ) - 1U) /* 19999 */

/** @brief Alternate function number for TIM4 on PB6/PB8/PB9 (AF2). */
#define GPIO_AF_TIM4            2U

/* Private variables ---------------------------------------------------------*/

/**
 * @brief Array of HW descriptors for all RGB lights in the system.
 *
 * Element [PORT_RGB_LIGHT_ID] holds the physical configuration of the single
 * RGB LED used in the Simone project.
 */
stm32f4_rgb_light_hw_t rgb_lights_arr[] =
{
    [PORT_RGB_LIGHT_ID] =
    {
        .p_red_port   = STM32F4_RGB_LIGHT_R_GPIO,
        .red_pin      = STM32F4_RGB_LIGHT_R_PIN,
        .p_green_port = STM32F4_RGB_LIGHT_G_GPIO,
        .green_pin    = STM32F4_RGB_LIGHT_G_PIN,
        .p_blue_port  = STM32F4_RGB_LIGHT_B_GPIO,
        .blue_pin     = STM32F4_RGB_LIGHT_B_PIN,
    }
};

/* Private function prototypes -----------------------------------------------*/

static stm32f4_rgb_light_hw_t *_stm32f4_rgb_light_get(uint32_t rgb_light_id);
static void                    _timer_pwm_config(uint32_t rgb_light_id);

/* Private functions ---------------------------------------------------------*/

/**
 * @brief Returns a pointer to the HW descriptor of the requested RGB light.
 *
 * @param rgb_light_id Identifier of the RGB light.
 * @return Pointer to the stm32f4_rgb_light_hw_t entry, or NULL if invalid.
 */
static stm32f4_rgb_light_hw_t *_stm32f4_rgb_light_get(uint32_t rgb_light_id)
{
    if (rgb_light_id >= (sizeof(rgb_lights_arr) / sizeof(rgb_lights_arr[0])))
    {
        return NULL;
    }
    return &rgb_lights_arr[rgb_light_id];
}

/**
 * @brief Configures TIM4 in PWM mode 1 at 50 Hz for the given RGB light.
 *
 * Enables the APB1 clock for TIM4, sets the prescaler and auto-reload for
 * 50 Hz, configures channels CH1, CH3 and CH4 in PWM mode 1, initialises all
 * duty cycles to 0 (LED off), and starts the timer.
 *
 * @param rgb_light_id Identifier of the RGB light. Only PORT_RGB_LIGHT_ID is
 *                     handled; other values are silently ignored.
 */
static void _timer_pwm_config(uint32_t rgb_light_id)
{
    if (rgb_light_id != PORT_RGB_LIGHT_ID)
    {
        return;
    }

    /* 1. Enable TIM4 clock (APB1). */
    RCC->APB1ENR |= RCC_APB1ENR_TIM4EN;

    /* 2. Set prescaler and auto-reload for 50 Hz. */
    TIM4->PSC = TIM4_PSC;
    TIM4->ARR = TIM4_ARR;

    /* 3. Configure CH1 (Red – PB6) in PWM mode 1, preload enabled.
     *    CCMR1 bits [6:4] = OC1M = 0b110 (PWM mode 1)
     *    CCMR1 bit  [3]   = OC1PE = 1    (preload enable)
     */
    TIM4->CCMR1 &= ~(TIM_CCMR1_OC1M | TIM_CCMR1_OC1PE);
    TIM4->CCMR1 |=  (TIM_CCMR1_OC1M_2 | TIM_CCMR1_OC1M_1 | TIM_CCMR1_OC1PE);

    /* 4. Configure CH3 (Green – PB8) in PWM mode 1, preload enabled.
     *    CCMR2 bits [14:12] = OC3M = 0b110
     *    CCMR2 bit  [11]    = OC3PE = 1
     */
    TIM4->CCMR2 &= ~(TIM_CCMR2_OC3M | TIM_CCMR2_OC3PE);
    TIM4->CCMR2 |=  (TIM_CCMR2_OC3M_2 | TIM_CCMR2_OC3M_1 | TIM_CCMR2_OC3PE);

    /* 5. Configure CH4 (Blue – PB9) in PWM mode 1, preload enabled.
     *    CCMR2 bits [22:20] = OC4M = 0b110
     *    CCMR2 bit  [19]    = OC4PE = 1
     */
    TIM4->CCMR2 &= ~(TIM_CCMR2_OC4M | TIM_CCMR2_OC4PE);
    TIM4->CCMR2 |=  (TIM_CCMR2_OC4M_2 | TIM_CCMR2_OC4M_1 | TIM_CCMR2_OC4PE);

    /* 6. Initialise all duty cycles to 0 (LED off). */
    TIM4->CCR1 = 0U;
    TIM4->CCR3 = 0U;
    TIM4->CCR4 = 0U;

    /* 7. Enable auto-reload preload (ARPE). */
    TIM4->CR1 |= TIM_CR1_ARPE;

    /* 8. Generate update event to load PSC/ARR into shadow registers. */
    TIM4->EGR  = TIM_EGR_UG;


}

/* Public functions ----------------------------------------------------------*/

/**
 * @brief Initialises the HW of the specified RGB light.
 *
 * Steps performed:
 *  1. Enable GPIO clocks for ports B.
 *  2. Set PB6, PB8, PB9 to Alternate Function mode (no pull).
 *  3. Assign AF2 (TIM4) to each pin.
 *  4. Call _timer_pwm_config() to configure TIM4.
 *  5. Turn the LED off (all duty cycles = 0).
 *
 * @param rgb_light_id Identifier of the RGB light to initialise.
 */
void port_rgb_light_init(uint32_t rgb_light_id)
{
    stm32f4_rgb_light_hw_t *p_hw = _stm32f4_rgb_light_get(rgb_light_id);

    if (p_hw == NULL)
    {
        return;
    }

    /* --- Enable GPIOB clock --- */
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOBEN;

    /* Helper macro: configure one pin in AF mode, no pull, high speed. */
#define _CONFIG_AF_PIN(port, pin, af)                                           \
    do {                                                                         \
        /* Mode: Alternate Function (0b10) */                                    \
        (port)->MODER  &= ~(0x3U << ((pin) * 2U));                              \
        (port)->MODER  |=  (0x2U << ((pin) * 2U));                              \
        /* No pull-up / pull-down */                                             \
        (port)->PUPDR  &= ~(0x3U << ((pin) * 2U));                              \
        /* Output type: push-pull (default, clear bit) */                        \
        (port)->OTYPER &= ~(0x1U << (pin));                                     \
        /* Speed: High */                                                         \
        (port)->OSPEEDR |= (0x2U << ((pin) * 2U));                              \
        /* Alternate function register (AFR[0] = AFRL for pins 0-7,             \
           AFR[1] = AFRH for pins 8-15) */                                       \
        if ((pin) < 8U) {                                                        \
            (port)->AFR[0] &= ~(0xFU << ((pin) * 4U));                          \
            (port)->AFR[0] |=  ((af)  << ((pin) * 4U));                         \
        } else {                                                                  \
            (port)->AFR[1] &= ~(0xFU << (((pin) - 8U) * 4U));                  \
            (port)->AFR[1] |=  ((af)  << (((pin) - 8U) * 4U));                 \
        }                                                                         \
    } while (0)

    /* Red   – PB6  → TIM4_CH1 (AF2) */
    _CONFIG_AF_PIN(p_hw->p_red_port,   p_hw->red_pin,   GPIO_AF_TIM4);
    /* Green – PB8  → TIM4_CH3 (AF2) */
    _CONFIG_AF_PIN(p_hw->p_green_port, p_hw->green_pin, GPIO_AF_TIM4);
    /* Blue  – PB9  → TIM4_CH4 (AF2) */
    _CONFIG_AF_PIN(p_hw->p_blue_port,  p_hw->blue_pin,  GPIO_AF_TIM4);

#undef _CONFIG_AF_PIN

    /* Configure TIM4 for PWM at 50 Hz. */
    _timer_pwm_config(rgb_light_id);

}

/**
 * @brief Sets the RGB color of the specified light using PWM duty cycles.
 *
 * Each component (0–COLOR_RGB_MAX_VALUE) is scaled to the timer period
 * (TIM4_ARR + 1). A component value of 0 disables the corresponding output
 * channel (CCxE = 0), reducing switching noise.
 *
 * @param rgb_light_id Identifier of the RGB light.
 * @param color        Pointer to the rgb_color_t with R, G, B values
 *                     in the range [0, COLOR_RGB_MAX_VALUE].
 */
void port_rgb_light_set_rgb(uint32_t rgb_light_id, rgb_color_t color)
{
    if (rgb_light_id != PORT_RGB_LIGHT_ID)
    {
        return;
    }

    // Quita el check de NULL (ya no es puntero)
    uint32_t period = TIM4_ARR + 1U;

    /* --- Red channel (CH1) --- */
    if (color.r == 0U)           // color.r en vez de color->r
    {
        TIM4->CCR1  = 0U;
        TIM4->CCER &= ~TIM_CCER_CC1E;
    }
    else
    {
        TIM4->CCR1  = (uint32_t)color.r * period / COLOR_RGB_MAX_VALUE;
        TIM4->CCER |= TIM_CCER_CC1E;
    }

    /* --- Green channel (CH3) --- */
    if (color.g == 0U)
    {
        TIM4->CCR3  = 0U;
        TIM4->CCER &= ~TIM_CCER_CC3E;
    }
    else
    {
        TIM4->CCR3  = (uint32_t)color.g * period / COLOR_RGB_MAX_VALUE;
        TIM4->CCER |= TIM_CCER_CC3E;
    }

    /* --- Blue channel (CH4) --- */
    if (color.b == 0U)
    {
        TIM4->CCR4  = 0U;
        TIM4->CCER &= ~TIM_CCER_CC4E;
    }
    else
    {
        TIM4->CCR4  = (uint32_t)color.b * period / COLOR_RGB_MAX_VALUE;
        TIM4->CCER |= TIM_CCER_CC4E;
    }
    TIM4->CR1 |= TIM_CR1_CEN;
}
