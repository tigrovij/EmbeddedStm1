# ADC/DMA lesson reference

These CubeMX-generated files preserve the earlier ADC/DMA peripheral setup:

- ADC1 scans PA0 (channel 0) and PA1 (channel 1).
- TIM2 TRGO triggers conversions at 1 kHz with the 16 MHz HSI clock.
- DMA2 Stream 0 transfers ADC readings and routes interrupts through HAL.

This is a configuration reference, excluded from the current servo lesson's
CMake target. Its main loop is empty; it does not start acquisition by itself.
The exercise logic is preserved separately in `Core/Src/adc_dma_lab.c` at the
repository root. When reusing these files, integrate that module's start/process
calls and ensure there is only one `ADC_IRQHandler` definition: both the module
and this reference interrupt file define it.

Shared HAL configuration, runtime sources, drivers, and startup assembly remain
in the main project. The historical relay and software-PWM modules are also kept
under the main project's `Core/Inc` and `Core/Src`, excluded from the active build.
