# RTC and OLED lesson

This exercise scans I2C, reports device addresses over USART1, and displays
DS1307 time on the SSD1306. Its two drivers and OLED demos are in this folder.

1. Enable I2C1 and USART1 in CubeMX and generate code. Use the pins configured
   in CubeMX for SDA, SCL and UART TX. Set USART1 to 115200 8N1 and use I2C
   standard mode (100 kHz) for the DS1307.
2. Add these files under `Exercises/rtc_oled` to the root
   `target_sources` list:
   - `rtc_oled.c`
   - `ds1307/ds1307.c`
   - `ssd1306/ssd1306.c`
   - `ssd1306/ssd1306_fonts.c`
   - `ssd1306/ssd1306_tests.c` if enabling the optional OLED demos
3. Add `Exercises/rtc_oled` to the root `target_include_directories` list.
4. Add `#include "rtc_oled.h"` in the Includes USER CODE block of `main.c`.
5. Call `rtc_oled_init(&hi2c1, &huart1);` in USER CODE block 2 and
   `rtc_oled_process();` in USER CODE block 3.

The OLED driver uses `hi2c1`, selected in `ssd1306/ssd1306_conf.h`. The scan
sends each detected 7-bit address as a raw byte followed by a newline. The
display refreshes once a second.
