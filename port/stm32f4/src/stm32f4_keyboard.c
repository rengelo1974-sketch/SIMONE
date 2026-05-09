/**
 * @file stm32f4_keyboard.c
 * @brief Portable functions to interact with the keyboard FSM library. All portable functions must be implemented in this file.
 * @author alumno1 alvaro.rarce@alumnos.upm.es
 * @author alumno2 adrian.rengel@alumnos.upm.es
 * @date fecha 10/03/2026
 */

/* Standard C includes */
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <math.h>

/* HW dependent includes */
#include "port_keyboard.h"
#include "port_system.h"
#include "keyboards.h"

/* Microcontroller dependent includes */
#include "stm32f4xx.h"
#include "stm32f4_system.h"
#include "stm32f4_keyboard.h"

/* Typedefs --------------------------------------------------------------------*/

/* Global variables */
/* Static arrays for main keyboard (pointed by the double pointers in the struct) */

/**
 * @brief Array of GPIO ports for the rows of the main keyboard.
 *
 */
static GPIO_TypeDef *keyboard_main_row_ports[] = {
    STM32F4_KEYBOARD_MAIN_ROW_0_GPIO,
    STM32F4_KEYBOARD_MAIN_ROW_1_GPIO,
    STM32F4_KEYBOARD_MAIN_ROW_2_GPIO,
    STM32F4_KEYBOARD_MAIN_ROW_3_GPIO};

/**
 * @brief Array of GPIO pins for the rows of the main keyboard.
 *
 */
static uint8_t keyboard_main_row_pins[] = {
    STM32F4_KEYBOARD_MAIN_ROW_0_PIN,
    STM32F4_KEYBOARD_MAIN_ROW_1_PIN,
    STM32F4_KEYBOARD_MAIN_ROW_2_PIN,
    STM32F4_KEYBOARD_MAIN_ROW_3_PIN};

/**
 * @brief Array of GPIO ports for the columns of the main keyboard.
 *
 */
static GPIO_TypeDef *keyboard_main_col_ports[] = {
    STM32F4_KEYBOARD_MAIN_COL_0_GPIO,
    STM32F4_KEYBOARD_MAIN_COL_1_GPIO,
    STM32F4_KEYBOARD_MAIN_COL_2_GPIO,
    STM32F4_KEYBOARD_MAIN_COL_3_GPIO};

/**
 * @brief Array of GPIO pins for the columns of the main keyboard.
 *
 */
static uint8_t keyboard_main_col_pins[] = {
    STM32F4_KEYBOARD_MAIN_COL_0_PIN,
    STM32F4_KEYBOARD_MAIN_COL_1_PIN,
    STM32F4_KEYBOARD_MAIN_COL_2_PIN,
    STM32F4_KEYBOARD_MAIN_COL_3_PIN};

stm32f4_keyboard_hw_t keyboards_arr[] = {
    {.p_row_ports = keyboard_main_row_ports,
     .p_row_pins = keyboard_main_row_pins,
     .p_col_ports = keyboard_main_col_ports,
     .p_col_pins = keyboard_main_col_pins,
     .p_keyboard = &standard_keyboard,
     .flag_key_pressed = false,
     .flag_row_timeout = false,
     .current_excited_row = -1}
};

/* Private functions ----------------------------------------------------------*/


/**
 * @brief Get the keyboard status struct with the given ID.
 *
 * @param keyboard_id Keyboard ID.
 * @return Pointer to the keyboard state struct.
 * @return NULL If the keyboard ID is not valid.
 */
stm32f4_keyboard_hw_t *_stm32f4_keyboard_get(uint8_t keyboard_id)
{
    return &keyboards_arr[keyboard_id];
}

/**
 * @brief Configure the timer that controls the column scanning. The timer should be configured to generate an interrupt at a regular interval (e.g., every 10 ms). The interrupt handler should call the port_keyboard_excite_next_row function to excite the next row and check for key presses.
 *
 * @param keyboard_id Keyboard ID.
 */
void _timer_scan_column_config(void) {
    /* 1. Habilitar reloj APB1 para TIM5 */
    RCC->APB1ENR |= RCC_APB1ENR_TIM5EN;
    
    /* 2, 3 y 4. Deshabilitar contador, habilitar ARPE y resetear contador */
    TIM5->CR1 &= ~TIM_CR1_CEN;
    TIM5->CR1 |= TIM_CR1_ARPE;
    TIM5->CNT = 0;
    
    /* 5. Cálculos para 25ms */
    double sysclk_as_double = (double)SystemCoreClock;
    double ms_as_double = (double)PORT_KEYBOARDS_TIMEOUT_MS;
    double target_val = (sysclk_as_double / 1000.0) * ms_as_double;
    
    double psc_val = 0.0;
    double arr_val = round(target_val / (psc_val + 1.0)) - 1.0;
    
    while (arr_val > 65535.0) {
        psc_val += 1.0;
        arr_val = round(target_val / (psc_val + 1.0)) - 1.0;
    }

    /* 6. Cargar registros */
    TIM5->PSC = (uint32_t)psc_val;
    TIM5->ARR = (uint32_t)arr_val;
    
    /* 7, 8, 9 y 10. Actualización, flag y NVIC */
    TIM5->EGR |= TIM_EGR_UG;
    TIM5->SR &= ~TIM_SR_UIF;
    TIM5->DIER |= TIM_DIER_UIE;
    NVIC_SetPriority(TIM5_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(), 2, 0));
}

/* Public functions -----------------------------------------------------------*/


void port_keyboard_init(uint8_t keyboard_id) {
    
    NVIC_SetPriorityGrouping(4); 

    stm32f4_keyboard_hw_t *p_keyboard = _stm32f4_keyboard_get(keyboard_id);


    for (int i = 0; i < p_keyboard->p_keyboard->num_rows; i++) {
        stm32f4_system_gpio_config(p_keyboard->p_row_ports[i], p_keyboard->p_row_pins[i], STM32F4_GPIO_MODE_OUT, STM32F4_GPIO_PUPDR_NOPULL);
    }
    for (int i = 0; i < p_keyboard->p_keyboard->num_cols; i++) {
        stm32f4_system_gpio_config(p_keyboard->p_col_ports[i], p_keyboard->p_col_pins[i], STM32F4_GPIO_MODE_IN, STM32F4_GPIO_PUPDR_PULLDOWN);
        stm32f4_system_gpio_config_exti(p_keyboard->p_col_ports[i], p_keyboard->p_col_pins[i], STM32F4_TRIGGER_BOTH_EDGE | STM32F4_TRIGGER_ENABLE_INTERR_REQ);
        stm32f4_system_gpio_exti_enable(p_keyboard->p_col_pins[i], 1, 1);
    }
    p_keyboard->current_excited_row = -1;
    p_keyboard->flag_row_timeout = false;
    p_keyboard->flag_key_pressed = false;
    _timer_scan_column_config();
}

 void port_keyboard_excite_row(uint8_t keyboard_id, uint8_t row_idx) {
    stm32f4_keyboard_hw_t *p_keyboard = _stm32f4_keyboard_get(keyboard_id);
    for(int i = 0; i < p_keyboard->p_keyboard->num_rows; i++) {
        if(i == row_idx) {
            stm32f4_system_gpio_write(p_keyboard->p_row_ports[i], p_keyboard->p_row_pins[i], true);
        } else {
            stm32f4_system_gpio_write(p_keyboard->p_row_ports[i], p_keyboard->p_row_pins[i], false);
        }
    }
}


void port_keyboard_excite_next_row(uint8_t keyboard_id) {
    stm32f4_keyboard_hw_t *p_keyboard = _stm32f4_keyboard_get(keyboard_id);
    p_keyboard->current_excited_row = (p_keyboard->current_excited_row + 1) % p_keyboard->p_keyboard->num_rows;
    port_keyboard_excite_row(keyboard_id, p_keyboard->current_excited_row);
}


bool port_keyboard_get_key_pressed_status(uint8_t keyboard_id) {
    stm32f4_keyboard_hw_t *p_keyboard = _stm32f4_keyboard_get(keyboard_id);
    return p_keyboard->flag_key_pressed;
}


void port_keyboard_set_key_pressed_status(uint8_t keyboard_id, bool status) {
    stm32f4_keyboard_hw_t *p_keyboard = _stm32f4_keyboard_get(keyboard_id);
    p_keyboard->flag_key_pressed = status;
}


bool port_keyboard_get_row_timeout_status(uint8_t keyboard_id) {
    stm32f4_keyboard_hw_t *p_keyboard = _stm32f4_keyboard_get(keyboard_id);
    return p_keyboard->flag_row_timeout;
}


void port_keyboard_set_row_timeout_status(uint8_t keyboard_id, bool status) {
    stm32f4_keyboard_hw_t *p_keyboard = _stm32f4_keyboard_get(keyboard_id);
    p_keyboard->flag_row_timeout = status;
}


char port_keyboard_get_key_value(uint8_t keyboard_id) {
    stm32f4_keyboard_hw_t *p_kb = _stm32f4_keyboard_get(keyboard_id);
    
    if (p_kb->current_excited_row >= 0 && p_kb->col_idx_interrupt >= 0) {
        // Fórmula: (fila * columnas) + columna
        int key_index = (p_kb->current_excited_row * p_kb->p_keyboard->num_cols) + p_kb->col_idx_interrupt;
        return p_kb->p_keyboard->keys[key_index];
    }
    return p_kb->p_keyboard->null_key;
}


char port_keyboard_get_invalid_key_value(uint8_t keyboard_id) {
    stm32f4_keyboard_hw_t *p_keyboard = _stm32f4_keyboard_get(keyboard_id);
    return p_keyboard->p_keyboard->null_key;
}


void port_keyboard_start_scan(uint8_t keyboard_id) {
    stm32f4_keyboard_hw_t *p_keyboard = _stm32f4_keyboard_get(keyboard_id);
    p_keyboard->flag_row_timeout = false;
    TIM5->CNT = 0;
    
    
    p_keyboard->current_excited_row = 0; 
    port_keyboard_excite_row(keyboard_id, 0);
    
    NVIC_EnableIRQ(TIM5_IRQn);
    TIM5->CR1 |= TIM_CR1_CEN;
}

 void port_keyboard_stop_scan(uint8_t keyboard_id) {
    stm32f4_keyboard_hw_t *p_keyboard = _stm32f4_keyboard_get(keyboard_id);
    TIM5->CR1 &= ~TIM_CR1_CEN;
    NVIC_DisableIRQ(TIM5_IRQn);
    for(int i = 0; i < p_keyboard->p_keyboard->num_rows; i++) {
        stm32f4_system_gpio_write(p_keyboard->p_row_ports[i], p_keyboard->p_row_pins[i], false);
    }
}
