#ifndef SAFE_DISPLAY_H
#define SAFE_DISPLAY_H

#include <stdint.h>

#define DISPLAY_DIGIT_COUNT 3U
#define DISPLAY_BLANK 0xFFU

/* CubeMX must initialize the open-drain GPIO before this call. */
void display_init(void);

/* Immediately release all outputs and clear both current and requested frames. */
void display_blank(void);

/* Publish all three digits together. Values outside 0..9 blank that position.
 * Call from the main loop; the new frame starts at the next digit-1 boundary. */
void display_set_digits(const uint8_t digits[DISPLAY_DIGIT_COUNT]);

/* Call only from the TIM2 update ISR at 1 kHz. No UART or delays here. */
void display_scan_isr(void);

#endif
