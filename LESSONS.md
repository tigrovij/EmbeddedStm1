# STM32F411 lessons

Start new work in [Core/Src/main.c](Core/Src/main.c), inside the CubeMX
`USER CODE` blocks. The root [stm32_start.ioc](stm32_start.ioc) contains the
16 MHz HSI starter with SWD and SysTick. Its application loop is empty.

~~~powershell
cmake --preset Debug
cmake --build --preset Debug
~~~

Firmware is written to `build/Debug/stm32_start.elf`.

All previous work is under [Exercises/](Exercises/). Each lesson keeps its
modules, configuration references, notes and any tests together.
Reusable DS1307 and SSD1306 drivers and the I2C scanner live in
[Drivers/Peripherals](Drivers/Peripherals/). To reuse the scanner, register
`i2c_scan.c` and its include directory in CMake, then call `i2c_scan_run()` with
an initialized I2C handle and a callback to receive the detected addresses.

| Lesson | Contents and reuse |
| --- | --- |
| [UART button link](Exercises/uart_button_link/README.md) | Module, CubeMX configuration and startup/callback instructions |
| [SPI link](Exercises/spi_link/README.md) | Six-byte READY exchange and sequence/struct exchange, with CubeMX configuration |
| [RTC and OLED](Exercises/rtc_oled/README.md) | DS1307 display and I2C scan using the shared drivers |
| [Audio player](Exercises/audio_player/README.md) | Standalone firmware snapshot using TIM4 PWM and a TIM2 tick |
| [Encoder safe](Exercises/encoder_safe/ARCHIVE.md) | Standalone firmware snapshot, documentation and six host test suites |
| [Encoder](Exercises/encoder/README.md) | Earlier encoder module and peripheral snapshot |
| [Servo and ADC](Exercises/servo_adc/README.md) | Register-based lesson and configuration snapshot |
| [ADC and DMA](Exercises/adc_dma/README.md) | Earlier ADC/DMA configuration reference |
| [Earlier peripheral modules](Exercises/legacy_exercises/README.md) | ADC/PWM, ADC/DMA, relay timing, servo/ADC and software PWM |

The audio-player and encoder-safe snapshots can be built from their own folders
with their Debug presets. They share HAL/CMSIS files from the root Drivers/
directory. The other snapshots include restoration instructions for the root
project. They retain their original hardware assignments.

For a new lesson, configure peripherals in the root IOC, regenerate code with
CubeMX, and keep custom code in its own module and USER CODE blocks. When
archiving it, save the module and its required IOC/configuration under Exercises/,
then return the root firmware to a starter.
