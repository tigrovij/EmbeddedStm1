#ifndef RTC_OLED_H
#define RTC_OLED_H

#include "stm32f4xx_hal.h"

void rtc_oled_init(I2C_HandleTypeDef *i2c, UART_HandleTypeDef *uart);
void rtc_oled_process(void);

#endif
