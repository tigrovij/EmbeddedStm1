# STM32 SPI1 slave

Select the same variant on both boards. See `Exercises/spi_link/README.md` in the
ESP32 repository for wiring.

Copy this exercise's `stm32_start.ioc` over the root `stm32_start.ioc` and
generate code in CubeMX. It configures SPI1 as a full-duplex, 8-bit, mode 0
slave with hardware NSS, the SPI1 interrupt enabled, and PA8 as READY.
The generated `hspi1` handle is initialized before USER CODE block 2.

| Variant | Add to `target_sources` in root CMake | Include in `main.c` | USER CODE block 2 | USER CODE block 3 |
| --- | --- | --- | --- | --- |
| Six-byte frames | `Exercises/spi_link/spi_frames.c` | `spi_frames.h` | `spi_lab_start();` | `spi_lab_poll();` |
| Sequence byte and struct | `Exercises/spi_link/spi_struct.c` | `spi_struct.h` | | `spi_struct_poll(&hspi1);` |

Add `Exercises/spi_link` to `target_include_directories` and put the selected
header in the Includes USER CODE block. The frames variant drives READY high
when it has armed the next transfer. The struct variant uses a blocking
receive and transmit and leaves READY low.
