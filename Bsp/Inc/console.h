#ifndef SAFE_CONSOLE_H
#define SAFE_CONSOLE_H

#include <stdbool.h>

#include "stm32f4xx_hal.h"

void console_init(UART_HandleTypeDef *uart);

/* Blocking UART output with a bounded timeout. Call from the main loop only. */
bool console_write(const char *text);

#endif
