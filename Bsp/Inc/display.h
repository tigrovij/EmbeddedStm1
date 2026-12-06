#ifndef SAFE_DISPLAY_H
#define SAFE_DISPLAY_H

#include <stdint.h>

#define DISPLAY_DIGIT_COUNT 3U
#define DISPLAY_BLANK 0xFFU

/* Гасить дисплей після налаштування open-drain GPIO через CubeMX. */
void display_init(void);

/* Негайно відпускає всі виходи й очищає поточний і підготовлений кадри. */
void display_blank(void);

/* Публікує три цифри разом; значення поза 0–9 гасять відповідну позицію.
 * Виклик з основного циклу, застосування — на початку наступного кадру. */
void display_set_digits(const uint8_t digits[DISPLAY_DIGIT_COUNT]);

/* Сканує одну цифру лише з TIM2 ISR на 1 кГц; без UART і затримок. */
void display_scan_isr(void);

#endif
