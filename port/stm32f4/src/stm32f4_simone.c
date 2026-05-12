/**
 * @file stm32f4_simone.c
 * @brief Portable functions to interact with the Simone FSM library. All portable functions must be implemented in this file.
 * @author alvaro.rarce@alumnos.upm.es
 * @author adrian.rengel@alumnos,upm.es
 * @date 20/04/2026
 */

/* Standard C includes */
#include <stdio.h>
#include <stdbool.h>
#include <stdint.h>
#include <math.h> // Used to compute the timer ARR and PSC values

#include "stm32f4xx.h"
#include "stm32f4_simone.h"
#include "port_simone.h"
#include "port_system.h"

/* Global variables */
stm32f4_simone_hw_t simone_hw;

/* Private functions ----------------------------------------------------------*/
static void _timer_simone_setup()
{
    /* 1. Habilitar reloj APB1 para TIM3 */
    RCC->APB1ENR |= RCC_APB1ENR_TIM3EN;

    /* 2, 3 y 4. Deshabilitar contador, habilitar ARPE y resetear contador */
    TIM3->CR1 &= ~TIM_CR1_CEN;
    TIM3->CR1 |= TIM_CR1_ARPE;
    TIM3->CNT = 0;

    /* 5. Calculos base - PSC y ARR se configuran en port_simone_set_timer_timeout */
    TIM3->EGR |= TIM_EGR_UG;
    TIM3->SR &= ~TIM_SR_UIF;
    TIM3->DIER |= TIM_DIER_UIE;
    NVIC_SetPriority(TIM3_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(), 3, 0));
}

void port_simone_set_timer_timeout(uint32_t duration_ms)
{
    TIM3->CR1 &= ~TIM_CR1_CEN;

    double target_val = ((double)SystemCoreClock / 1000.0) * (double)duration_ms;

    double psc_val = 0.0;
    double arr_val = round(target_val / (psc_val + 1.0)) - 1.0;

    while (arr_val > 65535.0) {
        psc_val += 1.0;
        arr_val = round(target_val / (psc_val + 1.0)) - 1.0;
    }

    TIM3->PSC = (uint32_t)psc_val;
    TIM3->ARR = (uint32_t)arr_val;
    TIM3->DIER |= TIM_DIER_UIE;
    TIM3->EGR |= TIM_EGR_UG;
    TIM3->SR &= ~TIM_SR_UIF;
    NVIC_ClearPendingIRQ(TIM3_IRQn);
    simone_hw.flag_timer_timeout = false;

    NVIC_EnableIRQ(TIM3_IRQn);
    TIM3->CR1 |= TIM_CR1_CEN;
}

void port_simone_stop_timer(void)
{
    TIM3->CR1 &= ~TIM_CR1_CEN;
    TIM3->DIER &= ~TIM_DIER_UIE;
}

bool port_simone_get_timeout_status(void)
{
    return simone_hw.flag_timer_timeout;
}

void port_simone_set_timeout_status(bool status)
{
    simone_hw.flag_timer_timeout = status;
}

void port_simone_init(void)
{
    simone_hw.flag_timer_timeout = false;
    _timer_simone_setup();
}