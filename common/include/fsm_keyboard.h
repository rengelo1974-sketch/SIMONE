/**
 * @file fsm_keyboard.h
 * @brief Header for fsm_keyboard.c file.
 * @author alumno1 alvaro.rarce@alumnos.upm.es
 * @author alumno2 adrian.rengel@alumnos.upm.es
 * @date fecha 10/03/2026
 */

#ifndef FSM_KEYBOARD_H_
#define FSM_KEYBOARD_H_

/* Includes ------------------------------------------------------------------*/
/* Standard C includes */
#include <stdint.h>
#include <stdbool.h>
#include "fsm.h"
/* Defines and enums ----------------------------------------------------------*/
/**
 * @brief States of the keyboard FSM.
 *
 */
enum FSM_KEYBOARD
{
    KEYBOARD_RELEASED_WAIT_ROW = 0, /*!< Keyboard is released, waiting for debounce time to pass after a row change */
    KEYBOARD_RELEASED_WAIT,         /*!< Keyboard is released, waiting for debounce time to pass after a key release */
    KEYBOARD_PRESSED,               /*!< Keyboard is pressed */
    KEYBOARD_PRESSED_WAIT           /*!< Keyboard is pressed, waiting for debounce time to pass after a key press */
};
/* Typedefs --------------------------------------------------------------------*/
/**
 * @brief Structure for the keyboard FSM.
 *
 */
typedef struct
{
    fsm_t f;                   /*!< Keyboard FSM */
    uint32_t debounce_time_ms; /*!< Time to wait for debounce */
    uint32_t next_timeout;     /*!< Time to wait for next state transition */
    uint32_t tick_pressed;     /*!< Time when key was pressed */
    char key_value;            /*!< Value of the key that is currently pressed */
    uint8_t keyboard_id;       /*!< ID of the keyboard */
    char invalid_key;          /*!< Value of the invalid key (null key) */
} fsm_keyboard_t;

/* Function prototypes and explanation -------------------------------------------------*/
/**
 * @brief Create a new keyboard FSM.
 *
 * @param debounce_time_ms Debounce time in milliseconds.
 * @param keyboard_id ID of the keyboard.
 * @return fsm_keyboard_t*
 */
fsm_keyboard_t *fsm_keyboard_new(uint32_t debounce_time_ms, uint8_t keyboard_id);

/**
 * @brief Destroy the keyboard FSM.
 *
 * @param p_fsm Pointer to the keyboard FSM to destroy.
 */
void fsm_keyboard_destroy(fsm_keyboard_t *p_fsm);

/**
 * @brief Fire the keyboard FSM.
 *
 * @param p_fsm Pointer to the keyboard FSM to fire.
 */
void fsm_keyboard_fire(fsm_keyboard_t *p_fsm);

/**
 * @brief Start the keyboard scanning.
 *
 * @param p_fsm Pointer to the keyboard FSM.
 */
void fsm_keyboard_start_scan(fsm_keyboard_t *p_fsm);

/**
 * @brief Stop the keyboard scanning.
 *
 * @param p_fsm Pointer to the keyboard FSM.
 */
void fsm_keyboard_stop_scan(fsm_keyboard_t *p_fsm);

/**
 * @brief Get the value of the currently pressed key.
 *
 * @param p_fsm Pointer to the keyboard FSM.
 * @return char Value of the currently pressed key, or null key if no key is pressed.
 */
char fsm_keyboard_get_key_value(fsm_keyboard_t *p_fsm);

/**
 * @brief Check if the last key pressed is valid.
 *
 * @param p_fsm Pointer to the keyboard FSM.
 * @return true if the currently pressed key is valid, false otherwise.
 */
bool fsm_keyboard_get_is_valid_key(fsm_keyboard_t *p_fsm);

/**
 * @brief Reset the key pressed of the last keyboard press.
 *
 * @param p_fsm Pointer to the keyboard FSM.
 */
void fsm_keyboard_reset_key_value(fsm_keyboard_t *p_fsm);

/**
 * @brief Check if the keyboard FSM is active, or not.
 *
 * @param p_fsm Pointer to the keyboard FSM.
 * @return true if the keyboard FSM is active, false otherwise.
 */
bool fsm_keyboard_check_activity(fsm_keyboard_t *p_fsm);
#endif /* FSM_KEYBOARD_H_ */
