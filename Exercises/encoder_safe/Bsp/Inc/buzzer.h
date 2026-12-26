#ifndef SAFE_BUZZER_H
#define SAFE_BUZZER_H

#include <stdbool.h>
#include <stdint.h>

#include "stm32f4xx_hal.h"

/* Прив'язує виключно TIM4/CH4; counter_hz — частота лічильника після PSC.
 * CubeMX має налаштувати PWM1/High, буферизацію ARR/CCR і прескейлер. */
bool buzzer_init(TIM_HandleTypeDef *timer, uint32_t counter_hz);

/* Задає тон із заповненням близько 50% або тишу при 0, лише з основного циклу.
 * Повертає false при недопустимому періоді чи помилці HAL; без затримок та IRQ. */
bool buzzer_set_frequency(uint32_t frequency_hz);

#endif
