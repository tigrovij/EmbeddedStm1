#ifndef SAFE_BUZZER_H
#define SAFE_BUZZER_H

#include <stdbool.h>
#include <stdint.h>

#include "stm32f4xx_hal.h"

/* Owns TIM4/channel 4 exclusively. CubeMX configures PWM1, active-high,
 * ARR/CCR preload and PSC. counter_hz is the timer clock AFTER prescaling. */
bool buzzer_init(TIM_HandleTypeDef *timer, uint32_t counter_hz);

/* Main loop only. Zero mutes; other values use about 50% duty.
 * Returns false for invalid periods or HAL failure; no delay or IRQ needed. */
bool buzzer_set_frequency(uint32_t frequency_hz);

#endif
