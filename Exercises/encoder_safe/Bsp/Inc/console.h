#ifndef SAFE_CONSOLE_H
#define SAFE_CONSOLE_H

#include <stdbool.h>

#include "stm32f4xx_hal.h"

/* Зберігає UART для подальшого виведення повідомлень. */
void console_init(UART_HandleTypeDef *uart);

/* Передає текст з обмеженим таймаутом; викликати лише з основного циклу. */
bool console_write(const char *text);

#endif
