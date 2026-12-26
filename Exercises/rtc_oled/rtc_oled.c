#include "rtc_oled.h"
#include "ds1307/ds1307.h"
#include "ssd1306/ssd1306.h"
#include "ssd1306/ssd1306_fonts.h"
#include "ssd1306/ssd1306_tests.h"

#include <stdio.h>

void rtc_oled_init(I2C_HandleTypeDef *i2c, UART_HandleTypeDef *uart)
{
    for (uint8_t address = 1; address < 128; address++)
    {
        HAL_StatusTypeDef status = HAL_I2C_IsDeviceReady(i2c, (uint16_t)(address << 1), 3, 5);
        if (status == HAL_OK)
        {
            HAL_UART_Transmit(uart, &address, 1, 1000);
            HAL_UART_Transmit(uart, (const uint8_t *)"\n", 1, 1000);
        }
    }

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
