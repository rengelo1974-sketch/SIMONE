/**
 * @file port_button.h
 * @brief Header for the portable functions to interact with the HW of the buttons. The functions must be implemented in the platform-specific code.
 * @author alumno1: alvaro.rarce@alumnos.upm.es
 * @author alumno2: adrian.rengel@alumnos.upm.es
 * @date fecha: 02/03/2026
 */

#ifndef PORT_BUTTON_H_
#define PORT_BUTTON_H_

/* Includes ------------------------------------------------------------------*/
/* Standard C includes */
#include <stdint.h>
#include <stdbool.h>

/* Defines and enums ----------------------------------------------------------*/
/* Defines */
// Define here all the button identifiers that are used in the system
#define PORT_USER_BUTTON_ID 0 /*!< ID of the user button 0. \*/
#define PORT_USER_BUTTON_DEBOUNCE_TIME_MS 200 /*!< Debounce time for the user button in milliseconds. \*/

/* Function prototypes and explanation -------------------------------------------------*/

/**
 * @brief Initialize the button with the given ID.
 *
 * @param button_id Button ID.
 */
void port_button_init(uint8_t button_id);


/** 
 * @brief Get the pressed status of the button with the given ID, considering debounce time.
 * @param button_id Button ID.
 * @return true if the button is pressed, false otherwise.
 * This function should implement a debounce mechanism to avoid false positives due to button bouncing.
 */
bool port_button_get_pressed(uint8_t button_id);
#endif