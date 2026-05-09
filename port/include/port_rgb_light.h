/**
 * @file port_rgb_light.h
 * @brief Header for the HW-dependent (PORT) part of the RGB light library.
 *
 * This file provides the interface for controlling an RGB LED using PWM signals
 * on the STM32 platform. It is hardware-dependent but not specific to a 
 * particular microcontroller model.
 *
 * @author SDG2 - ETSIT UPM
 * @date 2025
 */

#ifndef PORT_RGB_LIGHT_H_
#define PORT_RGB_LIGHT_H_

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
#include "rgb_colors.h"

/* Defines -------------------------------------------------------------------*/

/**
 * @brief Identifier for the rear RGB light.
 *
 * If there is only one RGB light in the system, assign it ID 0.
 */
#define PORT_RGB_LIGHT_ID 0

/* Function prototypes -------------------------------------------------------*/

/**
 * @brief Initializes the HW of the RGB light identified by the given ID.
 *
 * Configures the GPIO pins in alternate function mode and sets up the PWM
 * timer. The RGB light starts in the OFF state (duty cycle = 0 for all
 * channels).
 *
 * @param rgb_light_id Identifier of the RGB light to initialize.
 */
void port_rgb_light_init(uint32_t rgb_light_id);

/**
 * @brief Sets the color of the RGB light identified by the given ID.
 *
 * Translates the color components (0–COLOR_RGB_MAX_VALUE) to PWM duty cycles
 * and applies them to the timer channels. If a component value is 0, the
 * corresponding timer channel is disabled.
 *
 * @param rgb_light_id Identifier of the RGB light.
 * @param color        Pointer to the rgb_color_t structure with R, G, B values.
 */
void port_rgb_light_set_rgb(uint32_t rgb_light_id, rgb_color_t color);

#endif /* PORT_RGB_LIGHT_H_ */
