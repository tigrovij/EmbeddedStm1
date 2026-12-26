#ifndef AUDIO_BUZZER_H
#define AUDIO_BUZZER_H

#include <stdbool.h>
#include <stdint.h>

#include "stm32f4xx_hal.h"

bool buzzer_init(TIM_HandleTypeDef *timer, uint32_t counter_hz);

bool buzzer_set_frequency(uint32_t frequency_hz);

#endif
