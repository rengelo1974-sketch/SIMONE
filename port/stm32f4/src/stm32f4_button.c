/**
 * @file stm32f4_button.c
 * @brief Portable functions to interact with the button FSM library. All portable functions must be implemented in this file.
 * @author alumno1: alvaro.rarce@alumnos.upm.es
 * @author alumno2: adrian.rengel@alumnos.upm.es
 * @date fecha: 02/03/2026
 */

/* Includes ------------------------------------------------------------------*/
/* Standard C includes */

/* HW dependent includes */
#include <stdio.h>
#include "port_button.h" // Used to get general information about the buttons (ID, etc.)
#include "port_system.h" // Used to get the system tick

/* Microcontroller dependent includes */
#include "stm32f4_system.h"
#include "stm32f4_button.h" // Used to get the HW characteristics of the buttons (GPIO port, pin, etc.)

/* Global variables ------------------------------------------------------------*/

stm32f4_button_hw_t buttons_arr[] =
    {
        [PORT_USER_BUTTON_ID] = {.p_port = STM32F4_USER_BUTTON_GPIO, .pin = STM32F4_USER_BUTTON_PIN, .pupd_mode = STM32F4_GPIO_PUPDR_NOPULL}};

/* Private functions ----------------------------------------------------------*/
/**
 * @brief Get the button status struct with the given ID.
 *
 * @param button_id Button ID.
 *
 * @return Pointer to the button state struct.
 * @return NULL If the button ID is not valid.
 */
// stm32f4_button_get is a private function that retrieves the button struct from the buttons_arr array using the button ID. It checks if the button ID is valid and returns the pointer to the corresponding button struct. If the button ID is not valid, it returns NULL.
stm32f4_button_hw_t *_stm32f4_button_get(uint8_t button_id)
{
    // Return the pointer to the button with the given ID. If the ID is not valid, return NULL.
    if (button_id < sizeof(buttons_arr) / sizeof(buttons_arr[0]))
    {
        return &buttons_arr[button_id];
    }
    else
    {
        return NULL;
    }
}

/* Public functions -----------------------------------------------------------*/

void port_button_init(uint8_t button_id)
{
    // Retrieve the button struct using the private function and the button ID
    stm32f4_button_hw_t *p_button = _stm32f4_button_get(button_id);

    if (p_button != NULL)
    {
        // Step 2: Configure the GPIO pin as input with no pull-up or pull-down
        stm32f4_system_gpio_config(p_button->p_port, p_button->pin, STM32F4_GPIO_MODE_IN, p_button->pupd_mode);

        // Step 3: Configure the GPIO pin for interrupt on both rising and falling edges
        stm32f4_system_gpio_config_exti(p_button->p_port, p_button->pin, STM32F4_TRIGGER_BOTH_EDGE | STM32F4_TRIGGER_ENABLE_INTERR_REQ);

        // Step 4: Enable the interrupt line and set the priority
        stm32f4_system_gpio_exti_enable(p_button->pin, 1, 0); // Priority level 1, subpriority level 0
    }
}


bool port_button_get_pressed(uint8_t button_id)
{
    // Retrieve the button struct using the private function and the button ID
    stm32f4_button_hw_t *p_button = _stm32f4_button_get(button_id);

    // Return the current state of the button (pressed or not)
    if (p_button != NULL)
    {
        // Return the value of the flag_pressed field
        return p_button->flag_pressed;
    }
    else
    {
        return false; // If the button ID is not valid, return false (not pressed)
    }
}
