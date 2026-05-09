/**
 * @file fsm_simone.c
 * @brief Simone FSM main file.
 * @author alvaro.rarce@alumnos.upm.es
 * @author adrian.rengel@alumnos,upm.es
 * @date 20/04/2026
 */

/* Includes ------------------------------------------------------------------*/
/* Standard C includes */
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#include "port_system.h"
#include "port_simone.h"
#include "rgb_colors.h"
#include "fsm.h"
#include "fsm_simone.h"
#include "fsm_button.h"
#include "fsm_keyboard.h"
#include "fsm_rgb_light.h"


const rgb_color_t *p_colors_library[] = {&color_red, &color_green, &color_blue, &color_yellow, &color_turquoise, &color_white};

static char _get_key_from_color(rgb_color_t color)
{
    if (color.r == color_red.r && color.g == color_red.g && color.b == color_red.b)
    {
        return KEY_RED;
    }
    else if (color.r == color_green.r && color.g == color_green.g && color.b == color_green.b)
    {
        return KEY_GREEN;
    }
    else if (color.r == color_blue.r && color.g == color_blue.g && color.b == color_blue.b)
    {
        return KEY_BLUE;
    }
    else if (color.r == color_yellow.r && color.g == color_yellow.g && color.b == color_yellow.b)
    {
        return KEY_YELLOW;
    }
    else if (color.r == color_turquoise.r && color.g == color_turquoise.g && color.b == color_turquoise.b)
    {
        return KEY_TURQUOISE;
    }
    else if (color.r == color_white.r && color.g == color_white.g && color.b == color_white.b)
    {
        return KEY_WHITE;
    }
    else
    {
        return KEY_INVALID_COLOR;
    }
}

static rgb_color_t _get_color_from_key(char key)
{
    switch (key)
    {
    case KEY_RED:
        return color_red;
    case KEY_GREEN:
        return color_green;
    case KEY_BLUE:
        return color_blue;
    case KEY_YELLOW:
        return color_yellow;
    case KEY_TURQUOISE:
        return color_turquoise;
    case KEY_WHITE:
        return color_white;
    default:
        return color_off;
    }
}

/**
 * @brief 	Add a new color and intensity to the sequence.
 *
 * @param p_fsm_simone
 */
static void _add_color(fsm_simone_t *p_fsm_simone)
{
    /* 1. Generar indice aleatorio de color */
    int color_idx = rand() % NUMBER_OF_COLORS_GAME;

    /* 2. Generar intensidad aleatoria segun el nivel */
    int min_intensity;
    if (p_fsm_simone->level == LEVEL_EASY)
    {
        min_intensity = LEVEL_EASY_MIN_INTENSITY;
    }
    else if (p_fsm_simone->level == LEVEL_MEDIUM)
    {
        min_intensity = LEVEL_MEDIUM_MIN_INTENSITY;
    }
    else
    {
        min_intensity = LEVEL_HARD_MIN_INTENSITY;
    }
    int random_num = rand();
    random_num = (random_num % (LEVEL_MAX_INTENSITY - min_intensity + 1)) + min_intensity;

    /* 3. Si seq_idx ha llegado al maximo, resetear. Si no, guardar y incrementar */
    if (p_fsm_simone->seq_idx >= SEQUENCE_LENGTH)
    {
        p_fsm_simone->seq_idx = 0;
    }
    else
    {
        p_fsm_simone->seq_colors[p_fsm_simone->seq_idx] = *p_colors_library[color_idx];
        p_fsm_simone->seq_intensities[p_fsm_simone->seq_idx] = (uint8_t)random_num;
        p_fsm_simone->seq_idx++;
    }
}

/* State machine input or transition functions */

/**
 * @brief 	Check if the button has been pressed for the required time to turn ON the Simone system.
 *
 * @param p_this
 * @return true if the button has been pressed for the required time, false otherwise
 */
static bool check_on(fsm_t *p_this)
{
    fsm_simone_t *p_fsm = (fsm_simone_t *)p_this;
    return fsm_button_get_duration(p_fsm->p_fsm_button) >= p_fsm->on_off_press_time_ms;
}

/**
 * @brief 	Check if the button has been pressed for the required time to turn IDLE the system.
 *
 * @param p_this
 * @return true if the button has been pressed for the required time, false otherwise
 */
static bool check_off(fsm_t *p_this)
{
    fsm_simone_t *p_fsm = (fsm_simone_t *)p_this;
    return fsm_button_get_duration(p_fsm->p_fsm_button) >= p_fsm->on_off_press_time_ms;
}

/**
 * @brief Check if any of the elements of the system is active.
 *
 * @param p_this
 * @return true if there is activity in any of the subsystems, false otherwise
 */
static bool check_activity(fsm_t *p_this)
{
    fsm_simone_t *p_fsm = (fsm_simone_t *)p_this;
    return fsm_button_check_activity(p_fsm->p_fsm_button) || fsm_keyboard_check_activity(p_fsm->p_fsm_keyboard) || fsm_rgb_light_check_activity(p_fsm->p_fsm_rgb_light);
}

/**
 * @brief Check if all the elements of the system are inactive.
 *
 * @param p_this
 * @return true if there is no activity in any of the subsystems, false otherwise
 */
static bool check_no_activity(fsm_t *p_this)
{
    return !check_activity(p_this);
}

/**
 * @brief Check if the player has won the game.
 *
 * @param p_this
 * @return true if the player has won the game, false otherwise
 */
static bool check_winner(fsm_t *p_this)
{
    fsm_simone_t *p_fsm = (fsm_simone_t *)p_this;
    return (p_fsm->player_idx >= p_fsm->seq_idx) && (p_fsm->seq_idx >= SEQUENCE_LENGTH) && (p_fsm->level == LEVEL_HARD);
}

/**
 * @brief 	Check if the playback color timeout has occurred.
 *
 * @param p_this
 * @return true if the playback of the sequence is over and the timeout has expired, false otherwise
 */
static bool check_playback_color_timeout(fsm_t *p_this)
{
    return port_simone_get_timeout_status();
}

/**
 * @brief 	Check if the playback of the sequence is over and thus the player can start inputting the sequence.
 *
 * @param p_this
 * @return true if the playback of the sequence is over and the timeout has expired, false otherwise
 */
static bool check_playback_over(fsm_t *p_this)
{
    fsm_simone_t *p_fsm = (fsm_simone_t *)p_this;
    return p_fsm->playback_over && port_simone_get_timeout_status() && (p_fsm->playback_idx >= p_fsm->seq_idx);
}

/**
 * @brief Check if the player has finished the current sequence.
 *
 * @param p_this
 * @return true if the player has inputted all the colors of the sequence and the timeout for the last input has expired, false otherwise
 */
static bool check_player_round_end(fsm_t *p_this)
{
    fsm_simone_t *p_fsm = (fsm_simone_t *)p_this;
    return (p_fsm->player_idx >= p_fsm->seq_idx) && !((p_fsm->seq_idx >= SEQUENCE_LENGTH) && (p_fsm->level == LEVEL_HARD));
}

/**
 * @brief 	Check if the player key timeout has occurred. This is, the player has taken too long to press a key.
 *
 * @param p_this
 * @return true if the timeout for waiting for the player input has expired, false otherwise
 */
static bool check_player_key_timeout(fsm_t *p_this)
{
    return port_simone_get_timeout_status();
}

/**
 * @brief Check if a new color has been added to the sequence.
 *
 * @param p_this
 * @return true if the player has inputted a key that matches the expected color in the sequence, false otherwise
 */
static bool check_color_added(fsm_t *p_this)
{
    fsm_simone_t *p_fsm = (fsm_simone_t *)p_this;
    return p_fsm->seq_idx != p_fsm->player_idx;
}

/**
 * @brief 	Check if the input feedback time has finished and if the pressed key is correct.
 *
 * @param p_this
 * @return true if the player has inputted a key that matches the expected color in the sequence, false otherwise
 */
static bool check_input_valid(fsm_t *p_this)
{
    fsm_simone_t *p_fsm = (fsm_simone_t *)p_this;
    if (!port_simone_get_timeout_status())
    {
        return false;
    }
    char expected_key = _get_key_from_color(p_fsm->seq_colors[p_fsm->player_idx]);
    return p_fsm->player_key == expected_key;
}

/**
 * @brief 	Check if the input feedback time has finished and if the pressed key is correct.
 *
 * @param p_this
 * @return true if the player has inputted a key that does not match the expected color in the sequence, false otherwise
 */
static bool check_input_invalid(fsm_t *p_this)
{
    fsm_simone_t *p_fsm = (fsm_simone_t *)p_this;
    if (!port_simone_get_timeout_status())
    {
        return false;
    }
    char expected_key = _get_key_from_color(p_fsm->seq_colors[p_fsm->player_idx]);
    return p_fsm->player_key != expected_key;
}

/**
 * @brief Check if any key has been pressed by the player.
 *
 * @param p_this
 * @return true if the player has pressed a key that matches the expected color in the sequence, false otherwise
 */
static bool check_any_key_pressed(fsm_t *p_this)
{
    fsm_simone_t *p_fsm = (fsm_simone_t *)p_this;
    return fsm_keyboard_get_is_valid_key(p_fsm->p_fsm_keyboard);
}

/* State machine output or action functions */

/**
 * @brief Initialize the Simone game.
 * 
 * @param p_this 
 */
static void do_init_game(fsm_t *p_this)
{
    fsm_simone_t *p_fsm = (fsm_simone_t *)p_this;

    fsm_button_reset_duration(p_fsm->p_fsm_button);
    fsm_keyboard_reset_key_value(p_fsm->p_fsm_keyboard);

    p_fsm->seq_idx = 0;
    p_fsm->playback_idx = 0;
    p_fsm->player_idx = 0;
    p_fsm->playback_over = false;
    p_fsm->level = LEVEL_EASY;
    p_fsm->player_key = p_fsm->p_fsm_keyboard->invalid_key;

    for (int i = 0; i < SEQUENCE_LENGTH; i++) {
        p_fsm->seq_colors[i] = color_off;
        p_fsm->seq_intensities[i] = 0;
    }

    _add_color(p_fsm);
    fsm_rgb_light_set_status(p_fsm->p_fsm_rgb_light, true);

    printf("[SIMONE][%ld] Simone game INIT\n", port_system_get_millis());
}

/**
 * @brief Add a new color to the current sequence.
 * 
 * @param p_this 
 */
static void do_add_color(fsm_t *p_this)
{
    fsm_simone_t *p_fsm = (fsm_simone_t *)p_this;

    port_simone_stop_timer();
    fsm_keyboard_stop_scan(p_fsm->p_fsm_keyboard);

    /* Si hemos completado la secuencia maxima, subir de nivel */
    if (p_fsm->seq_idx >= SEQUENCE_LENGTH) {
        if (p_fsm->level < LEVEL_HARD) {
            p_fsm->level++;
            printf("[SIMONE][%ld] Level up! Now at level %d\n", port_system_get_millis(), p_fsm->level);
        }
        p_fsm->seq_idx = 0;
    }

    p_fsm->playback_idx = 0;
    p_fsm->player_idx = 0;
    p_fsm->playback_over = false;

    _add_color(p_fsm);
}

/**
 * @brief Start the low power mode while the Simone is IDLE.
 * 
 * @param p_this 
 */
static void do_sleep_idle(fsm_t *p_this)
{
    port_system_sleep();
}

/**
 * @brief Start the low power mode while the Simone is PLAYBACK.
 * 
 * @param p_this 
 */
static void do_sleep_playback(fsm_t *p_this)
{
    port_system_sleep();
}

/**
 * @brief Turn the Simone system IDLE.
 * 
 * @param p_this 
 */
static void do_stop_simone(fsm_t *p_this)
{
    fsm_simone_t *p_fsm = (fsm_simone_t *)p_this;
    fsm_button_reset_duration(p_fsm->p_fsm_button);
    fsm_rgb_light_set_status(p_fsm->p_fsm_rgb_light, false);
    p_fsm->level = LEVEL_EASY;
    printf("[SIMONE][%ld] Game stopped. Press button to start a new game.\n", port_system_get_millis());
}

/**
 * @brief Handle the winning status of the game.
 * 
 * @param p_this 
 */
static void do_winner(fsm_t *p_this)
{
    fsm_simone_t *p_fsm = (fsm_simone_t *)p_this;
    port_simone_stop_timer();
    printf("[SIMONE][%ld] You WIN! You remembered %d colors at the hardest level!\n",
           port_system_get_millis(), p_fsm->player_idx);
}

/**
 * @brief Handle the game over status of the game.
 * 
 * Logging for debugging and player feedback
 * @param p_this 
 */
static void do_game_over_timeout(fsm_t *p_this)
{
    fsm_simone_t *p_fsm = (fsm_simone_t *)p_this;

    port_simone_stop_timer();

    printf("[SIMONE][%ld] Game Over! Timeout. You remembered %d colors.\n",
           port_system_get_millis(), p_fsm->player_idx);

    p_fsm->seq_idx = 0;
    p_fsm->player_idx = 0;
    p_fsm->playback_idx = 0;
    p_fsm->player_key = p_fsm->p_fsm_keyboard->invalid_key;
    p_fsm->playback_over = false;

    fsm_keyboard_stop_scan(p_fsm->p_fsm_keyboard);
}

/**
 * @brief Handle the playback of the current sequence to the player.
 * 
 * @param p_this 
 */
static void do_playback(fsm_t *p_this)
{
    fsm_simone_t *p_fsm = (fsm_simone_t *)p_this;

    /* Detener escaneo del teclado para evitar entradas espurias */
    fsm_keyboard_stop_scan(p_fsm->p_fsm_keyboard);

    port_simone_set_timeout_status(false);

    if (!p_fsm->playback_over) {
        /* Fase ON: mostrar color */
        fsm_rgb_light_set_color_intensity(p_fsm->p_fsm_rgb_light,
            p_fsm->seq_colors[p_fsm->playback_idx],
            p_fsm->seq_intensities[p_fsm->playback_idx]);

        uint32_t on_time;
        if (p_fsm->level == LEVEL_EASY) {
            on_time = SIMONE_TIME_ON_LEVEL_EASY_MS;
        } else if (p_fsm->level == LEVEL_MEDIUM) {
            on_time = SIMONE_TIME_ON_LEVEL_MEDIUM_MS;
        } else {
            on_time = SIMONE_TIME_ON_LEVEL_HARD_MS;
        }
        port_simone_set_timer_timeout(on_time);
        p_fsm->playback_over = true;
    } else {
        /* Fase OFF: apagar entre colores */
        fsm_rgb_light_set_color_intensity(p_fsm->p_fsm_rgb_light, color_off, 0);
        p_fsm->playback_idx++;

        if (p_fsm->playback_idx >= p_fsm->seq_idx) {
            /* Fin del playback */
            port_simone_set_timer_timeout(SIMONE_TIME_OFF_BETWEEN_COLORS_MS);
        } else {
            port_simone_set_timer_timeout(SIMONE_TIME_OFF_BETWEEN_COLORS_MS);
            p_fsm->playback_over = false;
        }
    }
}

/**
 * @brief Start the player input sequence. Prepare the system for player input.
 * 
 * @param p_this 
 */
static void do_start_player_sequence(fsm_t *p_this)
{
    fsm_simone_t *p_fsm = (fsm_simone_t *)p_this;

    p_fsm->playback_over = false;
    p_fsm->player_idx = 0;
    p_fsm->playback_idx = 0;

    fsm_rgb_light_set_color_intensity(p_fsm->p_fsm_rgb_light, color_off, 0);
    port_simone_set_timer_timeout(SIMONE_TIME_WAIT_INPUT_MS);
    fsm_keyboard_start_scan(p_fsm->p_fsm_keyboard);

    printf("[SIMONE][%ld] Your turn! You have %d seconds per key.\n",
           port_system_get_millis(), SIMONE_TIME_WAIT_INPUT_MS / 1000);
}

/**
 * @brief Handle a valid key press from the player.
 * 
 * @param p_this 
 */
static void do_valid_key(fsm_t *p_this)
{
    fsm_simone_t *p_fsm = (fsm_simone_t *)p_this;

    fsm_rgb_light_set_color_intensity(p_fsm->p_fsm_rgb_light, color_off, 0);
    p_fsm->player_idx++;
    p_fsm->player_key = p_fsm->p_fsm_keyboard->invalid_key;
    port_simone_set_timer_timeout(SIMONE_TIME_WAIT_INPUT_MS);
}

/**
 * @brief Handle an invalid key press from the player.
 * 
 * @param p_this 
 */
static void do_game_over_invalid_key(fsm_t *p_this)
{
    fsm_simone_t *p_fsm = (fsm_simone_t *)p_this;

    fsm_rgb_light_set_color_intensity(p_fsm->p_fsm_rgb_light, color_off, 0);

    char expected_key = _get_key_from_color(p_fsm->seq_colors[p_fsm->player_idx]);
    printf("[SIMONE][%ld] Game Over! Expected '%c' but got '%c'. You remembered %d colors.\n",
           port_system_get_millis(), expected_key, p_fsm->player_key, p_fsm->player_idx);

    p_fsm->seq_idx = 0;
    p_fsm->player_idx = 0;
    p_fsm->playback_idx = 0;
    p_fsm->player_key = p_fsm->p_fsm_keyboard->invalid_key;
    p_fsm->playback_over = false;

    port_simone_stop_timer();
    fsm_keyboard_stop_scan(p_fsm->p_fsm_keyboard);
}

/**
 * @brief Capture the player's key input and provide visual feedback.
 * 
 * @param p_this 
 */
static void do_capture_input(fsm_t *p_this)
{
    fsm_simone_t *p_fsm = (fsm_simone_t *)p_this;

    p_fsm->player_key = fsm_keyboard_get_key_value(p_fsm->p_fsm_keyboard);
    fsm_keyboard_reset_key_value(p_fsm->p_fsm_keyboard);

    rgb_color_t color = _get_color_from_key(p_fsm->player_key);
    fsm_rgb_light_set_color_intensity(p_fsm->p_fsm_rgb_light, color, LEVEL_MAX_INTENSITY);

    port_simone_set_timer_timeout(SIMONE_TIME_VISUAL_FEEDBACK_MS);
}

/**
 * @brief Array representing the transitions table of the FSM Simone.
 * 
 */
static fsm_trans_t fsm_trans_simone[] = {
    /* IDLE: encendido por usuario */
    {IDLE, check_on, ADD_COLOR, do_init_game},
    /* IDLE: sin actividad -> dormir */
    {IDLE, check_no_activity, SLEEP_WHILE_IDLE, do_sleep_idle},

    /* ADD_COLOR: color añadido -> reproducir */
    {ADD_COLOR, check_color_added, PLAYBACK, do_playback},

    /* PLAYBACK: apagado manual */
    {PLAYBACK, check_off, IDLE, do_stop_simone},
    /* PLAYBACK: reproduccion terminada -> turno jugador */
    {PLAYBACK, check_playback_over, WAIT_KEY, do_start_player_sequence},
    /* PLAYBACK: sin actividad -> dormir */
    {PLAYBACK, check_no_activity, SLEEP_WHILE_PLAYBACK, do_sleep_playback},

    /* WAIT_KEY: apagado manual */
    {WAIT_KEY, check_off, IDLE, do_stop_simone},
    /* WAIT_KEY: victoria final */
    {WAIT_KEY, check_winner, IDLE, do_winner},
    /* WAIT_KEY: timeout jugador */
    {WAIT_KEY, check_player_key_timeout, IDLE, do_game_over_timeout},
    /* WAIT_KEY: fin de ronda */
    {WAIT_KEY, check_player_round_end, ADD_COLOR, do_add_color},
    /* WAIT_KEY: tecla pulsada */
    {WAIT_KEY, check_any_key_pressed, VERIFY_INPUT, do_capture_input},

    /* VERIFY_INPUT: tecla correcta */
    {VERIFY_INPUT, check_input_valid, WAIT_KEY, do_valid_key},
    /* VERIFY_INPUT: tecla incorrecta */
    {VERIFY_INPUT, check_input_invalid, IDLE, do_game_over_invalid_key},

    /* SLEEP_WHILE_IDLE: actividad detectada -> volver a IDLE */
    {SLEEP_WHILE_IDLE, check_activity, IDLE, NULL},
    /* SLEEP_WHILE_IDLE: sin actividad -> autotransicion */
    {SLEEP_WHILE_IDLE, check_no_activity, SLEEP_WHILE_IDLE, do_sleep_idle},

    /* SLEEP_WHILE_PLAYBACK: playback terminado -> turno jugador */
    {SLEEP_WHILE_PLAYBACK, check_playback_over, WAIT_KEY, do_start_player_sequence},
    /* SLEEP_WHILE_PLAYBACK: timeout color/pausa -> volver a PLAYBACK */
    {SLEEP_WHILE_PLAYBACK, check_playback_color_timeout, PLAYBACK, do_playback},
    /* SLEEP_WHILE_PLAYBACK: sin actividad -> autotransicion */
    {SLEEP_WHILE_PLAYBACK, check_no_activity, SLEEP_WHILE_PLAYBACK, do_sleep_playback},

    /* Fin de tabla */
    {-1, NULL, -1, NULL} puta 
};

/**
 * @brief Create a new Simone FSM.
 * 
 * @param p_fsm_simone 
 * @param p_fsm_button 
 * @param on_off_press_time_ms 
 * @param p_fsm_keyboard 
 * @param p_fsm_rgb_light 
 * @param level 
 */
static void fsm_simone_init(fsm_simone_t *p_fsm_simone, fsm_button_t *p_fsm_button, uint32_t on_off_press_time_ms, fsm_keyboard_t *p_fsm_keyboard, fsm_rgb_light_t *p_fsm_rgb_light, uint8_t level)
{
    fsm_init(&p_fsm_simone->f, fsm_trans_simone);

    port_simone_init();

    p_fsm_simone->p_fsm_button = p_fsm_button;
    p_fsm_simone->p_fsm_keyboard = p_fsm_keyboard;
    p_fsm_simone->p_fsm_rgb_light = p_fsm_rgb_light;
    p_fsm_simone->on_off_press_time_ms = on_off_press_time_ms;
    p_fsm_simone->level = level;

    srand(time(NULL));

    printf("[SIMONE] Press button to start a new game.\n");
}

fsm_simone_t *fsm_simone_new(fsm_button_t *p_fsm_button, uint32_t on_off_press_time_ms, fsm_keyboard_t *p_fsm_keyboard, fsm_rgb_light_t *p_fsm_rgb_light, uint8_t level)
{
    fsm_simone_t *p_fsm_simone = malloc(sizeof(fsm_simone_t));
    fsm_simone_init(p_fsm_simone, p_fsm_button, on_off_press_time_ms, p_fsm_keyboard, p_fsm_rgb_light, level);
    return p_fsm_simone;
}

void fsm_simone_fire(fsm_simone_t *p_fsm)
{
    fsm_fire(&p_fsm->f);
}

void fsm_simone_destroy(fsm_simone_t *p_fsm)
{
    free(&p_fsm->f);
}