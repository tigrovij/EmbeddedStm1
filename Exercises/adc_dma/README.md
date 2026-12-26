# ADC/DMA lesson reference

These CubeMX-generated files preserve the earlier ADC/DMA peripheral setup:

- ADC1 scans PA0 (channel 0) and PA1 (channel 1).
- TIM2 TRGO triggers conversions at 1 kHz with the 16 MHz HSI clock.
- DMA2 Stream 0 transfers ADC readings and routes interrupts through HAL.

This folder is a peripheral configuration reference. Its main loop is empty.
The acquisition module is in [../legacy_exercises/Core/Src/adc_dma_lab.c](../legacy_exercises/Core/Src/adc_dma_lab.c).
When restoring the lesson, integrate that module's start/process calls and keep
one ADC_IRQHandler definition. Both the module and this reference interrupt file
provide one.

Shared HAL/CMSIS drivers and runtime files are in the root project. The earlier
relay, PWM and servo modules are in [../legacy_exercises/](../legacy_exercises/).