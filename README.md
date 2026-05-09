# Simone — Juego de memoria / Memory game on STM32F446RE

Acceso a la documentación y API del proyecto en [este enlace](https://sdg2dieupm.github.io/simone/).

## Authors

* Álvaro Rodríguez Arce — email: [alvaro.rarce@alumnos.upm.es](mailto:alvaro.rarce@alumnos.upm.es)
* Adrian Rengel Sanchez — email: [adrian.rengel@alumnos.upm.es](mailto:adrian.rengel@alumnos.upm.es)

**[ES]** Este proyecto implementa una versión digital del clásico juego de memoria electrónico **Simón dice** sobre una placa **STM32F446RE Nucleo**. El sistema muestra una secuencia aleatoria de colores mediante un LED RGB y el jugador debe reproducirla pulsando las teclas correspondientes en un teclado matricial. La arquitectura se basa en **Máquinas de Estado Finito (FSM)**, una por periférico hardware, coordinadas por una FSM central de juego. El juego incluye tres niveles de dificultad (fácil, medio, difícil) y modos de bajo consumo.

**[EN]** This project implements a digital version of the classic **Simon Says** electronic memory game on an **STM32F446RE Nucleo board**. The system displays a random sequence of colours through an RGB LED and the player must reproduce it by pressing the corresponding keys on a matrix keyboard. The architecture is based on **Finite State Machines (FSM)**, one per hardware peripheral, all coordinated by a central game FSM. The game includes three difficulty levels (easy, medium, hard) and low-power sleep modes.


## Version 1

**[ES]** Implementación de la FSM del botón (`fsm_button`) sobre el STM32F446RE. La FSM gestiona el estado de un pulsador con filtrado de **rebotes** (*debounce*) por software, detectando tanto pulsaciones cortas como largas. La duración de cada pulsación queda almacenada y puede ser consultada por la aplicación. Enlace a la [FSM del botón](fsm__button_8c.html).

**[EN]** Implementation of the button FSM (`fsm_button`) on the STM32F446RE. The FSM manages the state of a push button with software **debounce** filtering, detecting both short and long presses. The duration of each press is stored and can be queried by the application. Link to the [button FSM](fsm__button_8c.html).


## Version 2

**[ES]** Implementación de la FSM del teclado matricial (`fsm_keyboard`). La FSM escanea filas y columnas para detectar pulsaciones de teclas, aplicando *debounce* para evitar lecturas espurias. La tecla pulsada se codifica como carácter y puede recuperarse mediante la API (`fsm_keyboard_get_key_value`). Enlace a la [FSM del teclado](fsm__keyboard_8c.html).

**[EN]** Implementation of the matrix keyboard FSM (`fsm_keyboard`). The FSM scans rows and columns to detect key presses, applying debounce to avoid spurious readings. The pressed key is encoded as a character and can be retrieved via the API (`fsm_keyboard_get_key_value`). Link to the [keyboard FSM](fsm__keyboard_8c.html).

## Version 3

**[ES]** Implementación de la FSM de la luz RGB (`fsm_rgb_light`) para controlar un LED RGB mediante señales PWM. La FSM permite configurar el color (`rgb_color_t`) y la intensidad en porcentaje (0–100 %), y dispone de una paleta de colores predefinida: rojo, verde, azul, amarillo, turquesa, blanco y apagado. Enlace a la [FSM de la luz RGB](fsm__rgb__light_8c.html).

**[EN]** Implementation of the RGB light FSM (`fsm_rgb_light`) to control an RGB LED via PWM signals. The FSM allows configuring the colour (`rgb_color_t`) and intensity as a percentage (0–100 %), and includes a predefined colour palette: red, green, blue, yellow, turquoise, white, and off. Link to the [RGB light FSM](fsm__rgb__light_8c.html).

## Version 4

**[ES]** Integración de todas las FSMs anteriores en la **FSM del juego Simone** (`fsm_simone`). El sistema genera una secuencia creciente de colores aleatorios con intensidades variables según la dificultad, la reproduce mediante el LED RGB y espera a que el jugador la repita pulsando las teclas del teclado. Una pulsación larga (≥ 1 s) sobre el botón inicia o detiene la partida. El jugador dispone de 5 s por tecla; si supera el tiempo o pulsa una tecla incorrecta, la partida termina. Al completar la secuencia máxima de 5 colores, el juego sube de nivel (fácil → medio → difícil). Enlace a la [FSM de Simone](fsm__simone_8c.html).

**[EN]** Integration of all previous FSMs into the **Simone game FSM** (`fsm_simone`). The system generates a growing sequence of random colours with variable intensities depending on the difficulty level, plays it back through the RGB LED, and waits for the player to reproduce it by pressing the keyboard keys. A long press (≥ 1 s) on the button starts or stops the game. The player has 5 s per key; if the timeout expires or a wrong key is pressed, the game is over. Completing the maximum sequence of 5 colours advances the difficulty (easy → medium → hard). Link to the [Simone FSM](fsm__simone_8c.html).

## Version 5

**[ES]** *(Pendiente — añadir descripción y enlace al vídeo de demostración.)*

**[EN]** *(Pending — add description and link to the demo video.)*
