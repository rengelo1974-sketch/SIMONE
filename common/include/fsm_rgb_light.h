/**
 * @file fsm_rgb_light.h
 * @brief Header for fsm_rgb_light.c file.
 *
 * @author Sistemas Digitales II
 * @date 2026-01-01
 */

#ifndef FSM_RGB_LIGHT_H_
#define FSM_RGB_LIGHT_H_

/* Includes ------------------------------------------------------------------*/
#include <stdint.h>
#include <stdbool.h>
#include "fsm.h"



/* Defines -------------------------------------------------------------------*/
#include "rgb_colors.h"
/**
 * @brief Maximum level of intensity in percentage.
 */
#define MAX_LEVEL_INTENSITY 100

/* Enumerations --------------------------------------------------------------*/

/**
 * @brief Enumerator for the RGB light system finite state machine.
 *
 * This enumerator defines the different states that the RGB light system FSM
 * can be in. Each state represents a specific condition of the RGB light system:
 * waiting for a status of RGB light, or showing the status of the RGB light.
 */
enum FSM_RGB_LIGHT_SYSTEM
{
    IDLE_RGB = 0, /*!< Starting state. Also comes here when there is no status
                       of RGB light, i.e. the RGB light system is inactive */
    SET_COLOR     /*!< State to show the status of the RGB light system */
};

/* Structs -------------------------------------------------------------------*/

/**
 * @brief Structure to define the FSM of the RGB light system.
 */
typedef struct
{
    fsm_t f;               /*!< RGB light system FSM. MUST be the first field */
    rgb_color_t color;     /*!< RGB color */
    uint8_t intensity_perc; /*!< Intensity in percentage */
    bool new_color;        /*!< Flag to indicate if a new color has to be set */
    rgb_color_t color_off;        /*!< Flag to indicate if the RGB light has to be turned off */
    rgb_color_t color_on;         /*!< Flag to indicate if the RGB light has to be turned on */
    bool status;           /*!< Flag to indicate if the RGB light is active */
    bool idle;             /*!< Flag to indicate if the RGB light being active is idle, or not */
    uint8_t rgb_light_id;  /*!< Unique RGB light system identifier number */
} fsm_rgb_light_t;

/* Function prototypes -------------------------------------------------------*/

/**
 * @brief Create a new RGB light FSM.
 *
 * This function creates a new RGB light FSM with the given RGB light ID.
 *
 * @param rgb_light_id RGB light ID. Must be unique.
 * @return fsm_rgb_light_t* Pointer to the RGB light FSM.
 */
fsm_rgb_light_t *fsm_rgb_light_new(uint8_t rgb_light_id);

/**
 * @brief Destroy an RGB light FSM.
 *
 * This function destroys an RGB light FSM and frees the memory.
 *
 * @param p_fsm Pointer to an fsm_rgb_light_t struct.
 */
void fsm_rgb_light_destroy(fsm_rgb_light_t *p_fsm);

/**
 * @brief Set the color and intensity of the RGB light.
 *
 * This function sets the color and intensity of the RGB light.
 *
 * @param p_fsm         Pointer to an fsm_rgb_light_t struct.
 * @param color         RGB color to set.
 * @param intensity_perc Intensity in percentage to set.
 */
void fsm_rgb_light_set_color_intensity(fsm_rgb_light_t *p_fsm, rgb_color_t color, uint8_t intensity_perc);

/**
 * @brief Fire the RGB light FSM.
 *
 * This function is used to fire the RGB light FSM. It is used to check the
 * transitions and execute the actions of the RGB light FSM.
 *
 * @param p_fsm Pointer to an fsm_rgb_light_t struct.
 */
void fsm_rgb_light_fire(fsm_rgb_light_t *p_fsm);

/**
 * @brief Get the status of the RGB light FSM.
 *
 * This function returns the status of the RGB light system.
 * This function might be used for testing and debugging purposes.
 *
 * @param p_fsm Pointer to an fsm_rgb_light_t struct.
 * @return true  If the RGB light system has been indicated to be active.
 * @return false If the RGB light system has been indicated to be paused.
 */
bool fsm_rgb_light_get_status(fsm_rgb_light_t *p_fsm);

/**
 * @brief Set the status of the RGB light FSM.
 *
 * This function is used to set the status of the RGB light system.
 * Indicating if the RGB light system is active or paused.
 *
 * @param p_fsm  Pointer to an fsm_rgb_light_t struct.
 * @param pause  Status of the RGB light system. true if the RGB light system
 *               is active, false if the RGB light system is paused.
 */
void fsm_rgb_light_set_status(fsm_rgb_light_t *p_fsm, bool pause);

/**
 * @brief Check if the RGB light system is active.
 *
 * This function checks if the RGB light system is active (status true and not idle).
 *
 * @param p_fsm Pointer to an fsm_rgb_light_t struct.
 * @return true  If the RGB light system is active and not idle.
 * @return false If the RGB light system is inactive or idle.
 */
bool fsm_rgb_light_check_activity(fsm_rgb_light_t *p_fsm);

#endif /* FSM_RGB_LIGHT_H_ */
