#include "rtc_oled.h"
#include "ds1307.h"
#include "i2c_scan.h"
#include "ssd1306.h"
#include "ssd1306_fonts.h"
#include "ssd1306_tests.h"

#include <stdio.h>

static void report_i2c_address(uint8_t address, void *context)
{
    UART_HandleTypeDef *uart = context;
    const uint8_t response[] = {address, '\n'};
    HAL_UART_Transmit(uart, response, sizeof(response), 1000);
}

void rtc_oled_init(I2C_HandleTypeDef *i2c, UART_HandleTypeDef *uart)
{
    i2c_scan_run(i2c, report_i2c_address, uart);

    ssd1306_Init();
    //ssd1306_TestAll();
    //ssd1306_TestSlavaUkraini();
    DS1307_Init(i2c);
}

void rtc_oled_process(void)
{
    char time[12] = {0};
    uint8_t second = DS1307_GetSecond();
    uint8_t minute = DS1307_GetMinute();
    uint8_t hour = DS1307_GetHour();

    snprintf(time, sizeof(time), "%02d:%02d:%02d", hour, minute, second);
    ssd1306_SetCursor(8, 8);
    ssd1306_WriteString(time, Font_11x18, White);
    ssd1306_UpdateScreen();
    HAL_Delay(1000);
}
