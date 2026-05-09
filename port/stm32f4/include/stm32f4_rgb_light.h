/**
 * @file stm32f4_rgb_light.h
 * @brief HW configuration header for the RGB light on the STM32F446RE.
 *
 * Defines the GPIO pins and declares the hardware descriptor structure and
 * array for all RGB lights in the system.
 *
 * Connections:
 *  - Red   LED → PB6  (TIM4_CH1, AF2)
 *  - Green LED → PB8  (TIM4_CH3, AF2)
 *  - Blue  LED → PB9  (TIM4_CH4, AF2)
 *
 * @author SDG2 - ETSIT UPM
 * @date 2025
 */

#ifndef STM32F4_RGB_LIGHT_H_
#define STM32F4_RGB_LIGHT_H_

/* Includes ------------------------------------------------------------------*/
#include "stm32f4xx.h"
#include "port_rgb_light.h"

/* Defines -------------------------------------------------------------------*/

/* ---- Red LED (PB6) ---- */
/** @brief GPIO port for the red LED. */
#define STM32F4_RGB_LIGHT_R_GPIO     GPIOB
/** @brief GPIO pin number for the red LED. */
#define STM32F4_RGB_LIGHT_R_PIN      6U

/* ---- Green LED (PB8) ---- */
/** @brief GPIO port for the green LED. */
#define STM32F4_RGB_LIGHT_G_GPIO   GPIOB
/** @brief GPIO pin number for the green LED. */
#define STM32F4_RGB_LIGHT_G_PIN    8U

/* ---- Blue LED (PB9) ---- */
/** @brief GPIO port for the blue LED. */
#define STM32F4_RGB_LIGHT_B_GPIO    GPIOB
/** @brief GPIO pin number for the blue LED. */
#define STM32F4_RGB_LIGHT_B_PIN     9U

/* Typedefs ------------------------------------------------------------------*/

/**
 * @brief Hardware descriptor for one RGB light.
 *
 * Holds the GPIO port and pin for each of the three color channels.
 */
typedef struct
{
    GPIO_TypeDef *p_red_port;   /*!< GPIO port for the red channel   */
    uint8_t       red_pin;      /*!< GPIO pin  for the red channel   */

    GPIO_TypeDef *p_green_port; /*!< GPIO port for the green channel */
    uint8_t       green_pin;    /*!< GPIO pin  for the green channel */

    GPIO_TypeDef *p_blue_port;  /*!< GPIO port for the blue channel  */
    uint8_t       blue_pin;     /*!< GPIO pin  for the blue channel  */
} stm32f4_rgb_light_hw_t;

/* Extern declarations -------------------------------------------------------*/

/**
 * @brief Array of HW descriptors for all RGB lights in the system.
 *
 * Indexed by the RGB light identifier (e.g. PORT_RGB_LIGHT_ID).
 * Defined in stm32f4_rgb_light.c.
 */
extern stm32f4_rgb_light_hw_t rgb_lights_arr[];

#endif /* STM32F4_RGB_LIGHT_H_ */
