#ifndef AUDIO_PLAYER_APP_H
#define AUDIO_PLAYER_APP_H

#include "stm32f4xx_hal.h"

void audio_player_app_init(TIM_HandleTypeDef *buzzer_timer);
void audio_player_app_process(void);
void audio_player_app_tick_isr(void);

#endif
