/**
 * @file fsm_button.h
 * @brief Header for fsm_button.c file.
 * @author alumno1: alvaro.rarce@alumnos.upm.es
 * @author alumno2: adrian.rengel@alumnos.upm.es
 * @date fecha: 02/03/2026
 */

#ifndef FSM_BUTTON_H_
#define FSM_BUTTON_H_

/* Includes ------------------------------------------------------------------*/
/* Standard C includes */
#include <stdint.h>
#include <stdbool.h>

/* Other includes */
#include "fsm.h"

/* Defines and enums ----------------------------------------------------------*/
/* Enums */

/**
 * @brief States of the button FSM.
 * 
 */
enum FSM_BUTTON {
    BUTTON_RELEASED = 0, /*!< Button is released */
    BUTTON_RELEASED_WAIT, /*!< Button is released, waiting for debounce time to pass */
    BUTTON_PRESSED, /*!< Button is pressed */
    BUTTON_PRESSED_WAIT /*!< Button is pressed, waiting for debounce time to pass */
};

/* Typedefs --------------------------------------------------------------------*/

/**
 * @brief Button FSM structure.
 * 
 */
typedef struct {
    fsm_t f; /* !< Button FSM  */
    uint32_t debounce_time_ms; /* !< Time to wait for debounce */
    uint32_t next_timeout; /* !< Time to wait for next state transition */
    uint32_t tick_pressed; /* !< Time when button was pressed */
    uint32_t duration; /* !< Duration of the button press */
    uint32_t button_id; /* !< ID of the button */
} fsm_button_t;

/* Function prototypes and explanation -------------------------------------------------*/

/**
 * @brief Creates a new button FSM.
 * @param debounce_time_ms Debounce time in milliseconds.
 * @param button_id Button ID.
 * @return Pointer to the new button FSM.
 */
fsm_button_t * fsm_button_new(uint32_t debounce_time_ms, uint8_t button_id); 

/**
 * @brief Destroys the button FSM.
 * 
 * @param p_fsm 
 */
void fsm_button_destroy(fsm_button_t *p_fsm);

/**
 * @brief Fires the button FSM.
 * 
 * @param p_fsm Pointer to the button FSM.
 */
void fsm_button_fire(fsm_button_t *p_fsm); 

/**
 * @brief Returns the duration of the last button press.
 * 
 * @param p_fsm Pointer to the button FSM.
 * @return Duration in milliseconds.
 */
uint32_t fsm_button_get_duration(fsm_button_t *p_fsm); 

/**
 * @brief Resets the duration of the last button press.
 * 
 * @param p_fsm Pointer to the button FSM.
 */
void fsm_button_reset_duration(fsm_button_t *p_fsm); 

/**
 * @brief Returns the debounce time of the button FSM.
 * 
 * @param p_fsm Pointer to the button FSM.
 * @return Debounce time in milliseconds.
 */
uint32_t fsm_button_get_debounce_time_ms(fsm_button_t *p_fsm); 

/**
 * @brief Checks if the button FSM is active, or not.
 * 
 * @param p_fsm Pointer to the button FSM.
 * @return true if the button FSM is active, false otherwise.
 */
bool fsm_button_check_activity(fsm_button_t *p_fsm); 

#endif