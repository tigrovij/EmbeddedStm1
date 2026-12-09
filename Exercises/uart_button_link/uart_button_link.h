#ifndef UART_BUTTON_LINK_H
#define UART_BUTTON_LINK_H

#include "stm32f4xx_hal.h"

void uart_button_link_init(UART_HandleTypeDef *uart);
void uart_button_link_process(void);
void uart_button_link_rx_complete(UART_HandleTypeDef *uart);

#endif
