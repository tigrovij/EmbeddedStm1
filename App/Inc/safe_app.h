#ifndef SAFE_APP_H
#define SAFE_APP_H

#include "stm32f4xx_hal.h"

/* Ініціалізує сейф із уже налаштованими UART і таймерами енкодера та бузера. */
void safe_app_init(UART_HandleTypeDef *console_uart, TIM_HandleTypeDef *encoder_timer,
                   TIM_HandleTypeDef *buzzer_timer);
/* Виконує одне опитування введення й оновлює стан, звук та індикацію. */
void safe_app_process(void);

#endif
