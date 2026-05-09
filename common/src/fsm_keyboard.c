/**
 * @file fsm_keyboard.c
 * @brief Keyboard sensor FSM main file.
 * @author alumno1 alvaro.rarce@alumnos.upm.es
 * @author alumno2 adrian.rengel@alumnos.upm.es
 * @date fecha 10/03/2026
 */

/* Includes ------------------------------------------------------------------*/
/* Standard C includes */
#include <stdlib.h>
#include <stdio.h>
/* HW dependent includes */
#include "port_system.h"
#include "port_keyboard.h"
/* Project includes */
#include "fsm.h"
#include "fsm_keyboard.h"
#include "keyboards.h"

/* Private functions -----------------------------------------------------------*/
/**
 * @brief Check if the row timeout has passed.
 *
 * @param p_this Pointer to an fsm_t struct than contains an fsm_keyboard_t.
 * @return true if row timeout has passed, false otherwise.
 */
static bool check_row_timeout(fsm_t *p_this)
{
    fsm_keyboard_t *p_fsm_keyboard = (fsm_keyboard_t *)p_this;
    return port_keyboard_get_row_timeout_status(p_fsm_keyboard->keyboard_id);
}

/**
 * @brief Check if the keyboard is pressed.
 *
 * @param p_this Pointer to an fsm_t struct than contains an fsm_keyboard_t.
 * @return true if keyboard is pressed, false otherwise.
 */
static bool check_keyboard_pressed(fsm_t *p_this)
{
    fsm_keyboard_t *p_fsm_keyboard = (fsm_keyboard_t *)p_this;
    return port_keyboard_get_key_pressed_status(p_fsm_keyboard->keyboard_id);
}

/**
 * @brief Check if the keyboard is released.
 *
 * @param p_this Pointer to an fsm_t struct than contains an fsm_keyboard_t.
 * @return true if keyboard is released, false otherwise.
 */
static bool check_keyboard_released(fsm_t *p_this)
{
    fsm_keyboard_t *p_fsm_keyboard = (fsm_keyboard_t *)p_this;
    return !port_keyboard_get_key_pressed_status(p_fsm_keyboard->keyboard_id);
}

/**
 * @brief Check if the timeout has passed.
 *
 * @param p_this Pointer to an fsm_t struct than contains an fsm_keyboard_t.
 * @return true if timeout has passed, false otherwise.
 */
static bool check_timeout(fsm_t *p_this)
{
    fsm_keyboard_t *p_fsm_keyboard = (fsm_keyboard_t *)p_this;
    return port_system_get_millis() > p_fsm_keyboard->next_timeout;
}
/* State machine input or transition functions */

/* State machine output or action functions */

/**
 * @brief Excite the next row of the keyboard.
 *
 * @param p_this Pointer to an fsm_t struct than contains an fsm_keyboard_t.
 */
void do_excite_next_row(fsm_t *p_this)
{
    fsm_keyboard_t *p_fsm_keyboard = (fsm_keyboard_t *)p_this;
    port_keyboard_set_row_timeout_status(p_fsm_keyboard->keyboard_id, false);
    port_keyboard_excite_next_row(p_fsm_keyboard->keyboard_id);
}

/**
 * @brief Store the tick when the keyboard is pressed.
 *
 * @param p_this Pointer to an fsm_t struct than contains an fsm_keyboard_t.
 */
static void do_store_tick_pressed(fsm_t *p_this)
{
    fsm_keyboard_t *p_fsm_keyboard = (fsm_keyboard_t *)p_this;
    uint32_t current_tick = port_system_get_millis();
    p_fsm_keyboard->tick_pressed = current_tick;
    p_fsm_keyboard->next_timeout = current_tick + p_fsm_keyboard->debounce_time_ms;
}

/**
 * @brief Store the value of the currently pressed key.
 *
 * @param p_this Pointer to an fsm_t struct than contains an fsm_keyboard_t.
 */
static void do_set_key_value(fsm_t *p_this)
{
    fsm_keyboard_t *p_fsm_keyboard = (fsm_keyboard_t *)p_this;
    uint32_t current_tick = port_system_get_millis();
    p_fsm_keyboard->next_timeout = current_tick + p_fsm_keyboard->debounce_time_ms;
    p_fsm_keyboard->key_value = port_keyboard_get_key_value(p_fsm_keyboard->keyboard_id);
}

/**
 * @brief Array representing the transitions table of the FSM keyboard.
 *
 */
static fsm_trans_t fsm_trans_keyboard[] = {
    /* Initial state: auto-transition to excite next row */
    {KEYBOARD_RELEASED_WAIT_ROW, check_row_timeout, KEYBOARD_RELEASED_WAIT_ROW, do_excite_next_row},
    /* Key pressed: store tick and wait for debounce */
    {KEYBOARD_RELEASED_WAIT_ROW, check_keyboard_pressed, KEYBOARD_PRESSED_WAIT, do_store_tick_pressed},
    /* Press debounce elapsed */
    {KEYBOARD_PRESSED_WAIT, check_timeout, KEYBOARD_PRESSED, NULL},
    /* Key released: store key value */
    {KEYBOARD_PRESSED, check_keyboard_released, KEYBOARD_RELEASED_WAIT, do_set_key_value},
    /* Release debounce elapsed: back to initial state */
    {KEYBOARD_RELEASED_WAIT, check_timeout, KEYBOARD_RELEASED_WAIT_ROW, NULL},
    /* End of table */
    {-1, NULL, -1, NULL}};
/* Other auxiliary functions */
/**
 * @brief Initialize the FSM keyboard.
 *
 * This function initializes the default values of the FSM struct and calls to the port to initialize the associated HW given the ID.
 *
 * This FSM implements an anti-debounce mechanism. Debounces (or very fast keyboard presses) lasting less than the debounce_time_ms are filtered out.
 *
 * The FSM stores the key_value of the last keyboard press. The user should ask for it using the function fsm_keyboard_get_key_value().
 *
 * At start and reset, the key value value must be 0 ms. A value of 0 ms means that there has not been a new keyboard press.
 *
 * @param p_fsm_keyboard Pointer to an fsm_keyboard_t struct.
 * @param debounce_time_ms Debounce time in milliseconds.
 * @param keyboard_id ID of the keyboard.
 */
static void fsm_keyboard_init(fsm_keyboard_t *p_fsm_keyboard, uint32_t debounce_time, uint8_t keyboard_id)
{
    // Initialize the FSM
    fsm_init(&p_fsm_keyboard->f, fsm_trans_keyboard);
    p_fsm_keyboard->debounce_time_ms = debounce_time;
    p_fsm_keyboard->keyboard_id = keyboard_id;
    p_fsm_keyboard->tick_pressed = 0;
    p_fsm_keyboard->next_timeout = 0;
    port_keyboard_init(keyboard_id);
    p_fsm_keyboard->invalid_key = port_keyboard_get_invalid_key_value(keyboard_id);
    p_fsm_keyboard->key_value = p_fsm_keyboard->invalid_key;
}

/* Public functions -----------------------------------------------------------*/
fsm_keyboard_t *fsm_keyboard_new(uint32_t debounce_time, uint8_t keyboard_id)
{
    fsm_keyboard_t *p_fsm_keyboard = malloc(sizeof(fsm_keyboard_t)); /* Do malloc to reserve memory of all other FSM elements, although it is interpreted as fsm_t (the first element of the structure) */
    fsm_keyboard_init(p_fsm_keyboard, debounce_time, keyboard_id);   /* Initialize the FSM */
    return p_fsm_keyboard;
}

void fsm_keyboard_start_scan(fsm_keyboard_t *p_fsm)
{
    port_keyboard_start_scan(p_fsm->keyboard_id);
}

void fsm_keyboard_stop_scan(fsm_keyboard_t *p_fsm)
{
    port_keyboard_stop_scan(p_fsm->keyboard_id);
}

char fsm_keyboard_get_key_value(fsm_keyboard_t *p_fsm)
{
    return p_fsm->key_value;
}

bool fsm_keyboard_get_is_valid_key(fsm_keyboard_t *p_fsm)
{
    return p_fsm->key_value != p_fsm->invalid_key;
}

void fsm_keyboard_reset_key_value(fsm_keyboard_t *p_fsm)
{
    p_fsm->key_value = p_fsm->invalid_key;
}

void fsm_keyboard_fire(fsm_keyboard_t *p_fsm)
{
    fsm_fire(&p_fsm->f);
}

void fsm_keyboard_destroy(fsm_keyboard_t *p_fsm)
{
    free(&p_fsm->f);
}

bool fsm_keyboard_check_activity(fsm_keyboard_t *p_fsm)
{
    return false;
}