# RTC and OLED lesson

This exercise scans I2C, reports device addresses over USART1, and displays
DS1307 time on the SSD1306. The shared drivers are in
[Drivers/Peripherals](../../Drivers/Peripherals/).

1. Enable I2C1 and USART1 in CubeMX and generate code. Use the pins configured
   in CubeMX for SDA, SCL and UART TX. Set USART1 to 115200 8N1 and use I2C
   standard mode (100 kHz) for the DS1307.
2. Add the exercise and shared drivers to the existing root CMake lists:

   ~~~cmake
   target_sources(${CMAKE_PROJECT_NAME} PRIVATE
       Exercises/rtc_oled/rtc_oled.c
       Drivers/Peripherals/ds1307/ds1307.c
       Drivers/Peripherals/i2c_scan/i2c_scan.c
       Drivers/Peripherals/ssd1306/ssd1306.c
       Drivers/Peripherals/ssd1306/ssd1306_fonts.c
   )

   target_include_directories(${CMAKE_PROJECT_NAME} PRIVATE
       Exercises/rtc_oled
       Drivers/Peripherals/ds1307
       Drivers/Peripherals/ssd1306
   )
   ~~~

   Add `Drivers/Peripherals/ssd1306/ssd1306_tests.c` to the sources if enabling
   the optional OLED demos.
3. Add `#include "rtc_oled.h"` in the Includes USER CODE block of `main.c`.
4. Call `rtc_oled_init(&hi2c1, &huart1);` in USER CODE block 2 and
   `rtc_oled_process();` in USER CODE block 3.

The OLED driver uses `hi2c1`, selected in
[ssd1306_conf.h](../../Drivers/Peripherals/ssd1306/ssd1306_conf.h).
The exercise uses the shared scanner and sends each detected 7-bit address
as a raw byte followed by a newline.
The display refreshes once a second.
