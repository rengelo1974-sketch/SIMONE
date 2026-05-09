/**
 * @file stm32f4_keyboard.h
 * @brief Header for stm32f4_keyboard.c file.
 * @author alumno1 alvaro.rarce@alumnos.upm.es
 * @author alumno2 adrian.rengel@alumnos.upm.es
 * @date fecha 10/03/2026
 */
#ifndef STM32F4_KEYBOARD_H_
#define STM32F4_KEYBOARD_H_

/* Includes ------------------------------------------------------------------*/
/* Standard C includes */
#include <stdint.h>
#include <stdbool.h>
/* HW dependent includes */
#include "stm32f4xx.h"
#include "keyboards.h"
/* Defines ----------------------------------------------------------*/
/* Defines */
#define STM32F4_KEYBOARD_MAIN_ROW_0_GPIO GPIOA /*!< Keyboard GPIO port for the first row */
#define STM32F4_KEYBOARD_MAIN_ROW_0_PIN 0      /*!< Keyboard GPIO pin for the first row */
#define STM32F4_KEYBOARD_MAIN_ROW_1_GPIO GPIOA /*!< Keyboard GPIO port for the second row */
#define STM32F4_KEYBOARD_MAIN_ROW_1_PIN 1      /*!< Keyboard GPIO pin for the second row */
#define STM32F4_KEYBOARD_MAIN_ROW_2_GPIO GPIOA /*!< Keyboard GPIO port for the third row */
#define STM32F4_KEYBOARD_MAIN_ROW_2_PIN 4      /*!< Keyboard GPIO pin for the third row */
#define STM32F4_KEYBOARD_MAIN_ROW_3_GPIO GPIOB /*!< Keyboard GPIO port for the fourth row */
#define STM32F4_KEYBOARD_MAIN_ROW_3_PIN 0      /*!< Keyboard GPIO pin for the fourth row */
#define STM32F4_KEYBOARD_MAIN_COL_0_GPIO GPIOA /*!< Keyboard GPIO port for the first column */
#define STM32F4_KEYBOARD_MAIN_COL_0_PIN 8      /*!< Keyboard GPIO pin for the first column */
#define STM32F4_KEYBOARD_MAIN_COL_1_GPIO GPIOB /*!< Keyboard GPIO port for the second column */
#define STM32F4_KEYBOARD_MAIN_COL_1_PIN 10     /*!< Keyboard GPIO pin for the second column */
#define STM32F4_KEYBOARD_MAIN_COL_2_GPIO GPIOB /*!< Keyboard GPIO port for the third column */
#define STM32F4_KEYBOARD_MAIN_COL_2_PIN 4      /*!< Keyboard GPIO pin for the third column */
#define STM32F4_KEYBOARD_MAIN_COL_3_GPIO GPIOB /*!< Keyboard GPIO port for the fourth column */
#define STM32F4_KEYBOARD_MAIN_COL_3_PIN 5      /*!< Keyboard GPIO pin for the fourth column */
/* Typedefs --------------------------------------------------------------------*/
/**
 * @brief Structure to define the HW dependencies of a keyboard status
 *
 */
typedef struct
{
    const keyboard_t *p_keyboard;
    GPIO_TypeDef **p_row_ports;
    uint8_t *p_row_pins;
    GPIO_TypeDef **p_col_ports;
    uint8_t *p_col_pins;
    bool flag_key_pressed;
    bool flag_row_timeout;
    int8_t col_idx_interrupt;
   int8_t current_excited_row;
} stm32f4_keyboard_hw_t;
/* Function prototypes and explanation -------------------------------------------------*/
/**
 * @brief Array of elements that represents the HW characteristics of the keyboards.
 * This is an extern variable that is defined in stm32f4_keyboard.c. It represents an array of hardware keyboards.
 * Array of elements that represents the HW characteristics of the keyboards.
 * This is an extern variable that is declared in stm32f4_keyboard.h. It represents an array of hardware keyboards.
 *
 */
extern stm32f4_keyboard_hw_t keyboards_arr[];

#endif /* STM32F4_KEYBOARD_H_ */
