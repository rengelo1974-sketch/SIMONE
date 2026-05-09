/**
 * @file port_keyboard.h
 * @brief Header for the portable functions to interact with the HW of the keyboards. The functions must be implemented in the platform-specific code.
 * @author alumno1 alvaro.rarce@alumnos.upm.es
 * @author alumno2 adrian.rengel@alumnos.upm.es
 * @date fecha 10/03/2026
 */
#ifndef PORT_KEYBOARD_H_
#define PORT_KEYBOARD_H_

/* Includes ------------------------------------------------------------------*/
/* Standard C includes */
#include <stdint.h>
#include <stdbool.h>

/* Defines and enums ----------------------------------------------------------*/
#define PORT_KEYBOARD_MAIN_ID 0                 /*!< Keyboard identifier that represents the keyboard of the system*/
#define PORT_KEYBOARDS_TIMEOUT_MS 25            /*!< Keyboard scanning timeout in milliseconds */
#define PORT_KEYBOARD_MAIN_DEBOUNCE_TIME_MS 200 /*!< Keyboard's keys debounce time in milliseconds */

/**
 *@brief Enumeration to define the columns indexes of the keyboard. This enumeration is used to identify the columns when handling the interrupts.
 *
 */
typedef enum{
    
    PORT_KEYBOARD_COL_0 = 0,
    PORT_KEYBOARD_COL_1,
    PORT_KEYBOARD_COL_2,
    PORT_KEYBOARD_COL_3
  }port_keyboard_col_t;
/* Function prototypes and explanation -------------------------------------------------*/

/**
 * @brief Update the row to be excited.
 *
 * @param keyboard_id	Keyboard ID. This index is used to get the correct keyboard status struct.
 */
void port_keyboard_excite_next_row(uint8_t keyboard_id);

/**
 * @brief Set the given row to high and lower the others.
 *
 * @param keyboard_id	ID of the keyboard to be scanned.
 * @param row_idx	Index of the row to be excited.
 */
void port_keyboard_excite_row(uint8_t keyboard_id, uint8_t row_idx);

/**
 * @brief Return the null key value of a given keyboard
 * This function retrieves the null key value defined in the keyboard layout.
 *
 * @param keyboard_id	ID of the keyboard to be scanned.
 * @return character representing the null key of the keyboard layout.
 */

char port_keyboard_get_invalid_key_value(uint8_t keyboard_id);

/**
 * @brief Return the status of the keyboard (pressed or not).
 *
 * @param keyboard_id	Keyboard ID. This index is used to get the correct keyboard status struct.
 * @return If the keyboard has been pressed
 * @return If the keyboard has not been pressed
 *
 */

bool port_keyboard_get_key_pressed_status(uint8_t keyboard_id);

/**
 * @brief Return the char representing the key pressed of a given keyboard based on its row that is being excited. This assumes that the matrix of chars is flattened (i.e., it is not a 2D array, but all rows are in a single array), thus it is necessary to calculate only one index.
 *
 * @param keyboard_id	Keyboard ID. This index is used to get the correct keyboard status struct.
 *
 * @return char Key value of the key pressed
 *
 */
char port_keyboard_get_key_value(uint8_t keyboard_id);

/**
 * @brief Return the status of the column timeout flag.
 *
 * @param keyboard_id	Keyboard ID. This index is used to get the correct keyboard status struct.
 *
 * @return true If the column timeout has occurred
 * @return false If the column timeout has not occurred
 */
bool port_keyboard_get_row_timeout_status(uint8_t keyboard_id);

/**
 * @brief Configure the HW specifications of a given keyboard.
 *
 * @param keyboard_id		Keyboard ID. This index is used to select the element of the keyboards_arr[] array
 *
 */
void port_keyboard_init(uint8_t keyboard_id);

/**
 * @brief Set the status of the keyboard (pressed or not).
 * This function is used to update the status of the keyboard when a key press is detected or cleared.
 *
 * @param keyboard_id	Keyboard ID. This index is used to get the correct keyboard status struct.
 * @param status	Status of the keyboard (pressed or not).
 *
 */
void port_keyboard_set_key_pressed_status(uint8_t keyboard_id, bool status);

/**
 * @brief Set the status of the row timeout flag. This function is used to update the status of the row timeout flag when a timeout occurs or is cleared.
 *
 * @param keyboard_id	Keyboard ID. This index is used to get the correct keyboard status struct.
 * @param status	New status of the row timeout flag
 *
 */

void port_keyboard_set_row_timeout_status(uint8_t keyboard_id, bool status);

/**
 * @brief Start the scanning of a keyboard. This function starts the scanning of a keyboard by enabling the timer that controls the duration of the column scanning and setting the first row to HIGH.
 *
 * @param keyboard_id	Keyboard ID. This index is used to get the correct keyboard status struct.
 *
 */
void port_keyboard_start_scan(uint8_t keyboard_id);

/**
 * @brief Stop the scanning of a keyboard.
 *
 * @param keyboard_id	Keyboard ID. This index is used to get the correct keyboard status struct.
 *
 */
void port_keyboard_stop_scan(uint8_t keyboard_id);

#endif /* PORT_KEYBOARD_H_ */
