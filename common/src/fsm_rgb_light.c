/**
 * @file fsm_rgb_light.c
 * @brief RGB light system FSM main file.
 *
 * @author Sistemas Digitales II
 * @date 2026-01-01
 */

/* Includes ------------------------------------------------------------------*/
#include <stdlib.h>
#include <stdio.h>
#include "port_rgb_light.h"
#include "port_system.h"
#include "fsm.h"
#include "fsm_rgb_light.h"

/* Private functions ---------------------------------------------------------*/

/**
 * @brief Apply correction to an RGB color based on the intensity value.
 *
 * This function takes a regular color and applies a reduction based on the
 * given intensity. Each channel is scaled by intensity_perc / 100.
 * Adding 0.5 before casting ensures proper rounding instead of truncation.
 *
 * @param p_color       Pointer to the color to be corrected.
 * @param intensity_perc Linear input intensity, in the range [0, 100].
 */
void _correct_rgb_light_levels(rgb_color_t *p_color, uint8_t intensity_perc)
{
    float scale = (float)intensity_perc / (float)MAX_LEVEL_INTENSITY;
    p_color->r = (uint8_t)((float)p_color->r * scale + 0.5f);
    p_color->g = (uint8_t)((float)p_color->g * scale + 0.5f);
    p_color->b = (uint8_t)((float)p_color->b * scale + 0.5f);
}

/* State machine input or transition functions --------------------------------*/

/**
 * @brief Check if the RGB light is set to be active (ON), independently if it
 *        is idle or not.
 *
 * @param p_this Pointer to an fsm_t struct that contains an fsm_rgb_light_t.
 * @return true  If the RGB light system has been indicated to be active.
 * @return false If the RGB light system has been indicated to be inactive.
 */
static bool check_active(fsm_t *p_this)
{
    fsm_rgb_light_t *p_fsm = (fsm_rgb_light_t *)p_this;
    return p_fsm->status;
}

/**
 * @brief Check if a new color has to be set.
 *
 * @param p_this Pointer to an fsm_t struct that contains an fsm_rgb_light_t.
 * @return true  If a new color has to be set.
 * @return false If a new color does not have to be set.
 */
static bool check_set_new_color(fsm_t *p_this)
{
    fsm_rgb_light_t *p_fsm = (fsm_rgb_light_t *)p_this;
    return p_fsm->new_color;
}

/**
 * @brief Check if the RGB light is set to be inactive (OFF).
 *
 * @param p_this Pointer to an fsm_t struct that contains an fsm_rgb_light_t.
 * @return true  If the RGB light system has been indicated to be inactive.
 * @return false If the RGB light system has been indicated to be active.
 */
static bool check_off(fsm_t *p_this)
{
    fsm_rgb_light_t *p_fsm = (fsm_rgb_light_t *)p_this;
    return !p_fsm->status;
}

/* State machine output or action functions -----------------------------------*/

/**
 * @brief Turn the RGB light system ON for the first time.
 *
 * @warning In this version the RGB light starts ON with no color. This is:
 *          the LED is turned ON but no color is set.
 *
 * @param p_this Pointer to an fsm_t struct that contains an fsm_rgb_light_t.
 */
static void do_set_on(fsm_t *p_this)
{
    fsm_rgb_light_t *p_fsm = (fsm_rgb_light_t *)p_this;
    port_rgb_light_set_rgb(p_fsm->rgb_light_id, p_fsm->color_off);
}

/**
 * @brief Set the color of the RGB LED according to the intensity stored in
 *        the FSM.
 *
 * @param p_this Pointer to an fsm_t struct that contains an fsm_rgb_light_t.
 */
static void do_set_color(fsm_t *p_this)
{

    fsm_rgb_light_t *p_fsm = (fsm_rgb_light_t *)p_this;

    /* Aplicar corrección directamente sobre p_fsm->color */
    _correct_rgb_light_levels(&p_fsm->color, p_fsm->intensity_perc);

    /* Enviar el color ya corregido al HW */
    port_rgb_light_set_rgb(p_fsm->rgb_light_id, p_fsm->color);

    /* Reset flags */
    p_fsm->new_color = false;
    p_fsm->idle = true;
}

/**
 * @brief Turn the RGB light system OFF.
 *
 * @param p_this Pointer to an fsm_t struct that contains an fsm_rgb_light_t.
 */
static void do_set_off(fsm_t *p_this)
{
    fsm_rgb_light_t *p_fsm = (fsm_rgb_light_t *)p_this;

    /* Turn LED off */
    port_rgb_light_set_rgb(p_fsm->rgb_light_id, p_fsm->color_off);

    /* Reset the idle flag */
    p_fsm->idle = false;
}

/* Transitions table ---------------------------------------------------------*/

/**
 * @brief Array representing the transitions table of the FSM RGB light.
 *
 * Transitions:
 *  - IDLE_RGB  + check_active       --> SET_COLOR  / do_set_on
 *  - SET_COLOR + check_set_new_color --> SET_COLOR  / do_set_color
 *  - SET_COLOR + check_off           --> IDLE_RGB   / do_set_off
 */
static fsm_trans_t fsm_trans_rgb_light[] = {
    {IDLE_RGB, check_active, SET_COLOR, do_set_on},
    {SET_COLOR, check_set_new_color, SET_COLOR, do_set_color},
    {SET_COLOR, check_off, IDLE_RGB, do_set_off},
    {-1, NULL, -1, NULL} /* End of transitions table */
};

/* Private FSM init ----------------------------------------------------------*/

/**
 * @brief Initialize an RGB light system FSM.
 *
 * This function initializes the default values of the FSM struct and calls to
 * the port to initialize the associated HW given the ID.
 *
 * @param p_fsm_rgb_light Pointer to the RGB light FSM.
 * @param rgb_light_id    Unique RGB light identifier number.
 */
static void fsm_rgb_light_init(fsm_rgb_light_t *p_fsm_rgb_light, uint8_t rgb_light_id)
{
    /* Initialize the FSM with the transitions table */
    fsm_init(&p_fsm_rgb_light->f, fsm_trans_rgb_light);

    /* Store the RGB light ID */
    p_fsm_rgb_light->rgb_light_id = rgb_light_id;

    /* Set intensity to maximum */
    p_fsm_rgb_light->intensity_perc = MAX_LEVEL_INTENSITY;

    /* Initialize color to OFF */
    p_fsm_rgb_light->color = p_fsm_rgb_light->color_off = (rgb_color_t){0, 0, 0};

    /* Initialize control flags */
    p_fsm_rgb_light->new_color = false;
    p_fsm_rgb_light->status = false;
    p_fsm_rgb_light->idle = false;

    /* Initialize the HW */
    port_rgb_light_init(rgb_light_id);
}

/* Public functions ----------------------------------------------------------*/

/**
 * @brief Create a new RGB light FSM.
 *
 * This function creates a new RGB light FSM with the given RGB light ID.
 *
 * @param rgb_light_id RGB light ID. Must be unique.
 * @return fsm_rgb_light_t* Pointer to the RGB light FSM.
 */
fsm_rgb_light_t *fsm_rgb_light_new(uint8_t rgb_light_id)
{
    fsm_rgb_light_t *p_fsm = (fsm_rgb_light_t *)malloc(sizeof(fsm_rgb_light_t));
    if (p_fsm != NULL)
    {
        fsm_rgb_light_init(p_fsm, rgb_light_id);
    }
    return p_fsm;
}

/**
 * @brief Destroy an RGB light FSM.
 *
 * This function destroys an RGB light FSM and frees the memory.
 *
 * @param p_fsm Pointer to an fsm_rgb_light_t struct.
 */
void fsm_rgb_light_destroy(fsm_rgb_light_t *p_fsm)
{
    free(p_fsm);
}

/**
 * @brief Fire the RGB light FSM.
 *
 * This function is used to fire the RGB light FSM. It is used to check the
 * transitions and execute the actions of the RGB light FSM.
 *
 * @param p_fsm Pointer to an fsm_rgb_light_t struct.
 */
void fsm_rgb_light_fire(fsm_rgb_light_t *p_fsm)
{
    fsm_fire(&p_fsm->f);
}

/**
 * @brief Set the color and intensity of the RGB light.
 *
 * This function sets the color and intensity of the RGB light. It also sets
 * the new_color flag to indicate that a new color has to be rendered.
 *
 * @param p_fsm          Pointer to an fsm_rgb_light_t struct.
 * @param color          RGB color to set.
 * @param intensity_perc Intensity in percentage to set.
 */
void fsm_rgb_light_set_color_intensity(fsm_rgb_light_t *p_fsm, rgb_color_t color, uint8_t intensity_perc)
{
    p_fsm->color = color;
    p_fsm->intensity_perc = intensity_perc;
    p_fsm->new_color = true;
    p_fsm->idle = false;
}

/**
 * @brief Get the status of the RGB light FSM.
 *
 * @param p_fsm Pointer to an fsm_rgb_light_t struct.
 * @return true  If the RGB light system has been indicated to be active.
 * @return false If the RGB light system has been indicated to be paused.
 */
bool fsm_rgb_light_get_status(fsm_rgb_light_t *p_fsm)
{
    return p_fsm->status;
}

/**
 * @brief Set the status of the RGB light FSM.
 *
 * @param p_fsm  Pointer to an fsm_rgb_light_t struct.
 * @param pause  New status value. true = active, false = paused.
 */
void fsm_rgb_light_set_status(fsm_rgb_light_t *p_fsm, bool pause)
{
    p_fsm->status = pause;
}

/**
 * @brief Check if the RGB light system is active and not idle.
 *
 * @param p_fsm Pointer to an fsm_rgb_light_t struct.
 * @return true  If the RGB light system is active and it is not idle.
 * @return false Otherwise.
 */
bool fsm_rgb_light_check_activity(fsm_rgb_light_t *p_fsm)
{
    return (p_fsm->status && !p_fsm->idle);
}

