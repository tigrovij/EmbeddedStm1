# Rotary Encoder Safe — STM32F411

A three-digit PIN interface built with an STM32F411CEU6 Black Pill, a rotary encoder, three seven-segment displays, and a PWM-driven buzzer.

- Default PIN: **123**.
- Either initial rotation direction is accepted.
- Reversing direction confirms a digit; reversing on the third digit submits the PIN.
- The encoder button resets the entry and cancels sound.
- Correct and incorrect entries play different melodies.
- A new entry starts automatically after the melody.
- Entries are unlimited.

## Components

| Reference | Component | Quantity |
| --- | --- | ---: |
| MCU | STM32F411CEU6 Black Pill | 1 |
| DS1–DS3 | 10016BB blue, common-anode seven-segment display | 3 |
| ENC1 | Rotary encoder module with CLK, DT, SW, +, GND | 1 |
| BZ1 | PWM-driven buzzer module with S, unused middle pin, − | 1 |
| Q1–Q3 | S8550 PNP transistor | 3 |
| Q4 | BC547B NPN transistor | 1 |
| D1 | 1N4007 diode | 1 |
| R1–R7 | 1 kΩ segment resistor | 7 |
| R8–R10 | 1 kΩ PNP base resistor | 3 |
| R11–R13, R17 | 10 kΩ base–emitter resistor | 4 |
| R14 | 100 Ω buzzer series resistor | 1 |
| R15–R16 | 220 Ω NPN base resistor | 2 |
| Programmer | ST-LINK with SWD | 1 |
| Console adapter | USB–TTL receiver | 1, optional |
| — | Breadboard, jumper wires, USB power/data connections | As required |

## Electrical schematic

Identical net labels in the diagrams refer to the same electrical connection. `E`, `B`, and `C` mean emitter, base, and collector. `NC` means leave the external pin unconnected.

### Power

```text
USB 5 V source
      |
      +---- Black Pill USB connector
                    |
                    +---- 5V header  ---- +5V net
                    +---- 3V3 header ---- +3V3 net
                    +---- GND header ---- GND net

+5V  ---- Q1.E, Q2.E, Q3.E
+3V3 ---- ENC1.+, R14
GND  ---- ENC1.GND, Q4.E, ST-LINK.GND, USB–TTL.GND
```

Power the Black Pill through its USB connector. Use the board's 5V and 3V3 headers for the circuit. Keep the ST-LINK 3.3 V power output and USB–TTL power outputs unconnected. Disconnect all USB power connections before changing wiring. Do not connect a separate power-supply output in parallel with the board's supply rails.

### Display pin numbering

View each display from the **front**, with its decimal point at the **bottom right**:

```text
             10   9   8   7   6
           +-------------------+
           |         a         |
           |       f   b       |
           |         g         |
           |       e   c       |
           |         d      dp |
           +-------------------+
              1   2   3   4   5
```

| Segment | Display pin |
| --- | ---: |
| a | 7 |
| b | 6 |
| c | 4 |
| d | 2 |
| e | 1 |
| f | 9 |
| g | 10 |
| Decimal point | 5, NC |
| Common anode | 3 and 8, internally connected |

Connect pin **3** to its display's PNP collector. Leave pin **8** without an external wire. Mount all three displays in the orientation shown above.

### Shared segment connections

Join the corresponding cathode pins of **all three displays**, then connect each shared net through its own resistor to the MCU:

```text
DS1.7  = DS2.7  = DS3.7  ---- R1  1 kΩ ---- PB12   (a)
DS1.6  = DS2.6  = DS3.6  ---- R2  1 kΩ ---- PB13   (b)
DS1.4  = DS2.4  = DS3.4  ---- R3  1 kΩ ---- PB14   (c)
DS1.2  = DS2.2  = DS3.2  ---- R4  1 kΩ ---- PB15   (d)
DS1.1  = DS2.1  = DS3.1  ---- R5  1 kΩ ---- PB6    (e)
DS1.9  = DS2.9  = DS3.9  ---- R6  1 kΩ ---- PB7    (f)
DS1.10 = DS2.10 = DS3.10 ---- R7  1 kΩ ---- PB8    (g)
```

Here `=` means a direct wire connection. DS1 is the left display, DS2 the middle, and DS3 the right. Each segment net contains exactly one shared 1 kΩ resistor. Leave all three decimal-point pins unconnected.

### Display selector circuits

Each display has a separate S8550 high-side switch:

```text
                                   Q1 / Q2 / Q3
                                    S8550 PNP
        +5V ------------+------------- E
                        |
                   R11 / R12 / R13
                       10 kΩ
                        |
  Selector GPIO -- Rbase-+------------- B
                   1 kΩ
                                      C ------ Display pin 3
```

The resistor and GPIO assignments for the three complete selector circuits are:

| Display | Transistor | Emitter | Collector | Base connection | Base–emitter resistor |
| --- | --- | --- | --- | --- | --- |
| DS1, left | Q1 | +5V | DS1 pin 3 | PA10 → R8 1 kΩ → Q1.B | R11 10 kΩ, Q1.B to Q1.E |
| DS2, middle | Q2 | +5V | DS2 pin 3 | PA9 → R9 1 kΩ → Q2.B | R12 10 kΩ, Q2.B to Q2.E |
| DS3, right | Q3 | +5V | DS3 pin 3 | PA8 → R10 1 kΩ → Q3.B | R13 10 kΩ, Q3.B to Q3.E |

Keep the three collector/anode nets separate. No display pin is connected directly to GND. The segment GPIOs and selector GPIOs are configured as **open-drain, no pull**, with an initial output level of High.

### Encoder

| Encoder pin | Black Pill connection |
| --- | --- |
| + | +3V3 |
| GND | GND |
| CLK | PA6 / TIM3_CH1 |
| DT | PA7 / TIM3_CH2 |
| SW | PA0 / PA0-WKUP |

PA6 and PA7 use AF2 with pull-ups. PA0 is an input with a pull-up; the button is active-low.

### Buzzer circuit

```text
                       BZ_S                        BZ_MINUS
+3V3 -- R14 100 Ω -------o------ BZ1: S to − ----------o-----------Q4.C
                         |                             |
                         +--- K [D1: 1N4007] A --------+

PB9 ---- R15 220 Ω ---- R16 220 Ω ----o----------------------------Q4.B
                                      |
                                  R17 10 kΩ
                                      |
GND ----------------------------------o----------------------------Q4.E

Q4 = BC547B NPN
D1: K = cathode, marked with a stripe; A = anode
BZ1 middle pin = NC
```

| Component terminal | Connection |
| --- | --- |
| R14 first end | +3V3 |
| R14 second end | BZ1.S and D1 cathode, striped end |
| BZ1.− | Q4 collector and D1 anode, unstriped end |
| BZ1 middle pin | NC |
| Q4 emitter | GND |
| Q4 base | R16 and R17 |
| R15 | PB9 to R16 |
| R16 | R15 to Q4 base; R15 and R16 are in series |
| R17 | Q4 base to Q4 emitter/GND |

PB9 uses **TIM4_CH4, AF2, push-pull, no pull**. The buzzer's `−` terminal is connected to Q4's collector, not directly to GND. D1 is connected across the buzzer, with its stripe toward `S`, after R14.

### Transistor orientation

For the TO-92 components used in this circuit, viewed with the **flat face and marking toward you, leads pointing down**:

| Device | Left lead | Middle lead | Right lead |
| --- | --- | --- | --- |
| S8550 | E | B | C |
| BC547B | C | B | E |

Match the E/B/C terminals to the exact transistor package before assembly.

### Programming and serial interfaces

| Interface | Adapter terminal | Black Pill terminal |
| --- | --- | --- |
| ST-LINK | SWDIO | PA13 / DIO |
| ST-LINK | SWCLK | PA14 / CLK |
| ST-LINK | GND | GND |
| ST-LINK | 3.3 V power output | NC |
| USB–TTL | RXD | PA2 / USART2_TX |
| USB–TTL | GND | GND |
| USB–TTL | TXD | NC |
| USB–TTL | 5V, VCC, 3V3 | NC |

Connect each adapter's USB plug to the computer. PA3 is configured as USART2_RX but has no external connection in this circuit. Use the Black Pill's onboard NRST button for a hardware reset.

## Operation

1. On startup, the left digit blinks at `0`; the other two positions are blank.
2. Rotate in either direction. Each mechanical click increments the active digit: `0 → 1 → … → 9 → 0`.
3. Reverse direction to confirm the digit and select the next position. The first reverse click sets the next digit to **0** without incrementing it.
4. After entering the third digit, reverse direction once more to submit the PIN.
5. A correct PIN remains visible with a rising success melody. An incorrect PIN blinks with an error melody.
6. When the melody finishes, entry restarts from the left digit at `0`. Rotation during the result is ignored.
7. Press the encoder button at any time to clear the entry and stop sound. Holding the button produces one reset.

A leading zero is entered by making ten clicks on the first position. Later zeroes can be confirmed immediately by reversing direction again.

### Example: enter 123

Starting from a fresh entry:

| Action | Display |
| --- | --- |
| 1 click clockwise | `1__` |
| 3 clicks counterclockwise | `12_` |
| 4 clicks clockwise | `123` |
| 1 click counterclockwise | Submit PIN |

`_` denotes a blank position. Swapping clockwise and counterclockwise throughout the sequence gives the same result.

## Firmware configuration

Open `stm32_start.ioc` in STM32CubeMX to view the peripheral configuration.

| Peripheral | Configuration |
| --- | --- |
| Clock | HSI, 16 MHz; HCLK/APB1/APB2 at 16 MHz |
| TIM2 | Internal clock, PSC 15, ARR 999; 1 kHz update interrupt, priority 2/0; display scan |
| TIM3 | Encoder TI1+TI2, PSC 0, ARR 65535, both input filters 15; PA6/PA7 |
| TIM4 | PWM channel 4, PSC 15, initial ARR 999, autoreload preload enabled, PWM mode 1, active-high, initial pulse 0; PB9 |
| USART2 | PA2 TX / PA3 RX, 115200 baud, 8 data bits, no parity, 1 stop bit, no flow control |
| SWD | PA13/PA14 |

TIM4 uses a 1 MHz counter clock. Tone generation uses approximately 50% duty; frequency zero is silent. Each display position is scanned every 3 ms. The active digit blinks with a 500 ms half-period. The encoder uses four timer counts per mechanical click and a 20 ms button debounce interval.

Keep **Project Manager → Code Generator → Keep User Code when re-generating** enabled.

Change the PIN in `App/Inc/safe_config.h`:

```c
#define SAFE_CONFIG_PIN {1U, 2U, 3U}
```

Use three values from 0 to 9. Rebuild and flash after changing the configuration. Melody note sequences are defined in `App/Src/melody.c`.

## Build and flash

Required tools on PATH:

- Arm GNU Toolchain (`arm-none-eabi-gcc`).
- CMake 3.22 or newer.
- Ninja.
- STM32CubeProgrammer CLI for flashing.

Run from this lesson folder (Exercises/encoder_safe):

```powershell
cmake --preset Debug
cmake --build --preset Debug
```

Firmware output: `build/Debug/stm32_start.elf`.

With the Black Pill powered through USB and ST-LINK connected over SWD:

```powershell
STM32_Programmer_CLI.exe -c port=SWD freq=950 -d build/Debug/stm32_start.elf -v -rst
```

## Serial console

Open the USB–TTL adapter's COM port with **115200 baud, 8N1, no flow control**. Select a terminal that supports backspace characters. Press NRST after opening the terminal to view the startup message.

The console displays the current entry and reports:

```text
PIN accepted.
Wrong PIN.
Entry reset.
```

The current digit is updated in place using `\b`.

## Source layout

| Location | Contents |
| --- | --- |
| `App/Inc`, `App/Src` | PIN state machine, application control, melody playback, configuration |
| `Bsp/Inc`, `Bsp/Src` | Display, encoder input, buzzer, UART console, board pin mapping |
| `Core` | CubeMX initialization, interrupt handlers, application entry points |
| `Drivers` | STM32 HAL and CMSIS |
| `cmake` | Toolchain and CubeMX build configuration |
| `stm32_start.ioc` | STM32CubeMX project |
