# Timer-driven audio player

This folder preserves the firmware from commit 236126f as a standalone lesson.
Its application modules are at the folder root, and Core/ contains the generated
startup, timer initialization and interrupt callbacks.

The buzzer uses TIM4 channel 4 on PB9. TIM2 advances the application tick every
50 ms. The application starts the existing short demonstration after boot.

From this folder, with the Arm GNU toolchain, CMake and Ninja on PATH:

~~~powershell
cmake --preset Debug
cmake --build --preset Debug
~~~

The output is build/Debug/stm32_start.elf. HAL and CMSIS are shared from the
repository's Drivers/ directory. This lesson's stm32_start.ioc records its
peripheral configuration. The root firmware is the starter for future work.
