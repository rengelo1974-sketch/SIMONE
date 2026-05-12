/**
 * @file interr.c
 * @brief Interrupt service routines for the STM32F4 platform.
 * @author SDG2. Román Cárdenas (r.cardenas@upm.es) and Josué Pagán (j.pagan@upm.es)
 * @date 2026-01-01
 */
// Include HW dependencies:
#include <stdint.h>
#include <stdbool.h>
#include "port_system.h"
#include "stm32f4_system.h"
#include "port_button.h"
#include "stm32f4_button.h"
#include "port_keyboard.h"
#include "stm32f4_keyboard.h"
#include "port_simone.h"

// Include headers of different port elements:

//------------------------------------------------------
// INTERRUPT SERVICE ROUTINES
//------------------------------------------------------

/**
 * @brief Interrupt service routine for the System tick timer (SysTick).
 *
 * @note This ISR is called when the SysTick timer generates an interrupt.
 * The program flow jumps to this ISR and increments the tick counter by one millisecond.
 * @warning **The variable `msTicks` must be declared volatile!** Just because it is modified by a call of an ISR, in order to avoid [*race conditions*](https://en.wikipedia.org/wiki/Race_condition). **Added to the definition** after *static*.
 *
 */
void SysTick_Handler(void)
{
    port_system_set_millis(port_system_get_millis() + 1);
}

/**
 * @brief Check the status of the column that has raised the interrupt and update the keyboard status struct accordingly.
 *
 * @param column_index Index of the column that has raised the interrupt. This index is used to identify the column in the keyboard status struct and update the flag_key_pressed and col_idx_interrupt variables.
 */
void _check_column_interrupt(uint8_t column_index)
{
    stm32f4_keyboard_hw_t *p_kb = &keyboards_arr[0];
    GPIO_TypeDef *p_port = p_kb->p_col_ports[column_index];
    uint8_t pin = p_kb->p_col_pins[column_index];

    bool is_high = stm32f4_system_gpio_read(p_port, pin);

    if (is_high)
    {
        p_kb->flag_key_pressed = true;
        p_kb->col_idx_interrupt = column_index;
    }
    else
    {
        p_kb->flag_key_pressed = false;
    }

    EXTI->PR = BIT_POS_TO_MASK(pin);
}

/**
 * @brief This function handles Px10-Px15 global interrupts.
 *
 *First, this function identifies the line/ pin which has raised the interruption. Then, perform the desired action. Before leaving it cleans the interrupt pending register.
 * For the user button, the action is to update the flag_pressed variable of the corresponding button status struct. For the keyboard columns, the action is to call the _check_column_interrupt function with the corresponding column index.
 */
void EXTI15_10_IRQHandler(void)
{
    port_system_systick_resume();
    if (EXTI->PR & BIT_POS_TO_MASK(buttons_arr[PORT_USER_BUTTON_ID].pin))
    {
        bool is_high = stm32f4_system_gpio_read(buttons_arr[PORT_USER_BUTTON_ID].p_port, buttons_arr[PORT_USER_BUTTON_ID].pin);
        buttons_arr[PORT_USER_BUTTON_ID].flag_pressed = !is_high;
        EXTI->PR = BIT_POS_TO_MASK(buttons_arr[PORT_USER_BUTTON_ID].pin);
    }
    if (EXTI->PR & BIT_POS_TO_MASK(STM32F4_KEYBOARD_MAIN_COL_1_PIN))
    {
        _check_column_interrupt(PORT_KEYBOARD_COL_1);
    }
}

/**
 * @brief This function handles Px5-Px9 global interrupts.
 *
 * This function is called when column lines (columns PORT_KEYBOARD_COL_0 and PORT_KEYBOARD_COL_3) generate interrupts. It checks which GPIO pin triggered the interrupt and calls the corresponding handler to process the key press event.
 */
void EXTI9_5_IRQHandler(void)
{
    port_system_systick_resume();
    if (EXTI->PR & BIT_POS_TO_MASK(STM32F4_KEYBOARD_MAIN_COL_0_PIN))
    {
        _check_column_interrupt(PORT_KEYBOARD_COL_0);
    }
    if (EXTI->PR & BIT_POS_TO_MASK(STM32F4_KEYBOARD_MAIN_COL_3_PIN))
    {
        _check_column_interrupt(PORT_KEYBOARD_COL_3);
    }
}

/**
 * @brief This function handles EXTI line 4 interrupt.
 *
 * This function is called when a column line (column PORT_KEYBOARD_COL_2) generates an interrupt. It checks if the corresponding GPIO pin is high, indicating that a key in that column has been pressed and released. If a key press is detected, it updates the keyboard state accordingly.
 */
void EXTI4_IRQHandler(void)
{
    port_system_systick_resume();
    _check_column_interrupt(PORT_KEYBOARD_COL_2);
}

/**
 * @brief Interrupt service routine for the TIM5 timer.
 *
 * This timer controls the duration of the row excitation in the keyboard. When the timer interrupt occurs, it indicates that the duration of the row excitation has expired and a new row can be excited.
 */
void TIM5_IRQHandler(void)
{
    TIM5->SR &= ~TIM_SR_UIF;
    port_keyboard_set_row_timeout_status(0, true);
}

/**
 * @brief Interrupt service routine for the TIM3 timer.
 * 
 * This timer controls the different timing events of the Simone game.
 * When the interrupt occurs it means that: a) the time of a color ON has passed, b) the time of the color OFF has passed, c) the time of waiting to a player keyboard pressed has passed.
 */
void TIM3_IRQHandler(void)
{
    port_system_systick_resume();
    TIM3->SR &= ~TIM_SR_UIF;
    port_simone_set_timeout_status(true);
}