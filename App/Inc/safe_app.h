#ifndef SAFE_APP_H
#define SAFE_APP_H

#include "stm32f4xx_hal.h"

/* Main-loop adapter for PIN rules, encoder, display and UART. */
void safe_app_init(UART_HandleTypeDef *console_uart, TIM_HandleTypeDef *encoder_timer,
                   TIM_HandleTypeDef *buzzer_timer);
void safe_app_process(void);

#endif
