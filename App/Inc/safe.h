#ifndef SAFE_H
#define SAFE_H

#include <stdint.h>

#define SAFE_PIN_LENGTH 3U

typedef enum
{
    SAFE_STATE_ENTRY,
    SAFE_STATE_ACCEPTED,
    SAFE_STATE_REJECTED,
} safe_state_t;

typedef enum
{
    SAFE_EVENT_NONE,
    SAFE_EVENT_DIGIT_CHANGED,
    SAFE_EVENT_DIGIT_CONFIRMED,
    SAFE_EVENT_ACCEPTED,
    SAFE_EVENT_REJECTED,
} safe_event_t;

typedef struct
{
    uint8_t pin[SAFE_PIN_LENGTH];
    uint8_t digits[SAFE_PIN_LENGTH];
    uint8_t active_digit;
    int8_t direction;
    safe_state_t state;
} safe_t;

/* pin contains exactly three values in 0..9. No HAL or time dependencies. */
void safe_init(safe_t *safe, const uint8_t pin[SAFE_PIN_LENGTH]);
void safe_reset(safe_t *safe);
/* One mechanical detent, direction +1 or -1. A reversal advances or submits. */
safe_event_t safe_rotate(safe_t *safe, int8_t direction);

#endif
