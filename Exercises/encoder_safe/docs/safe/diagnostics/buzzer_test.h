#ifndef SAFE_BUZZER_TEST_H
#define SAFE_BUZZER_TEST_H

#include "stm32f4xx_hal.h"

/* Archived hardware diagnostic; PIN entry is inactive in this mode. */
void buzzer_test_init(UART_HandleTypeDef *uart, TIM_HandleTypeDef *pwm_timer);
void buzzer_test_process(void);

#endif
