#ifndef SAFE_ENCODER_INPUT_H
#define SAFE_ENCODER_INPUT_H

#include <stdbool.h>
#include <stdint.h>

#define ENCODER_BUTTON_DEBOUNCE_MS 20U
/* Calibrated on the connected module: CW +4, CCW -4 per detent. */
#define ENCODER_COUNTS_PER_DETENT 4U

typedef enum
{
    ENCODER_BUTTON_NONE,
    ENCODER_BUTTON_PRESSED,
    ENCODER_BUTTON_RELEASED,
} encoder_button_event_t;

typedef struct
{
    uint16_t previous_counter;
    int32_t partial_counts;
    bool raw_pressed;
    bool stable_pressed;
    uint32_t raw_change_ms;
} encoder_input_t;

typedef struct
{
    int32_t delta_counts;
    int32_t delta_steps;
    encoder_button_event_t button;
} encoder_events_t;

/* Зберігає початковий стан; між опитуваннями має бути менше 32768 відліків.
 * Часові мітки підтримують переповнення 32-бітного лічильника. */
void encoder_input_init(encoder_input_t *input, uint16_t counter,
                        bool pressed, uint32_t now_ms);
/* Очищає рух перед новим введенням, зберігаючи стан обробки кнопки. */
void encoder_input_clear_motion(encoder_input_t *input, uint16_t counter);
/* Повертає зміни відліків, повні клацання та подію стабільного стану кнопки. */
encoder_events_t encoder_input_update(encoder_input_t *input, uint16_t counter,
                                      bool pressed, uint32_t now_ms);

#endif
