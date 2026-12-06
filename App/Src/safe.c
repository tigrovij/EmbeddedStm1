#include "safe.h"

/* Очищає набрані цифри та напрямок, зберігаючи заданий PIN. */
void safe_reset(safe_t *safe)
{
    for (unsigned digit = 0U; digit < SAFE_PIN_LENGTH; ++digit)
    {
        safe->digits[digit] = 0U;
    }
    safe->active_digit = 0U;
    safe->direction = 0;
    safe->state = SAFE_STATE_ENTRY;
}

/* Зберігає правильний PIN і готує нове введення. */
void safe_init(safe_t *safe, const uint8_t pin[SAFE_PIN_LENGTH])
{
    for (unsigned digit = 0U; digit < SAFE_PIN_LENGTH; ++digit)
    {
        safe->pin[digit] = pin[digit];
    }
    safe_reset(safe);
}

/* Обробляє клацання: збільшує цифру, переходить далі або перевіряє PIN. */
safe_event_t safe_rotate(safe_t *safe, int8_t direction)
{
    if (safe->state != SAFE_STATE_ENTRY || (direction != 1 && direction != -1))
    {
        return SAFE_EVENT_NONE;
    }

    if (safe->direction != 0 && direction != safe->direction)
    {
        if (safe->active_digit + 1U < SAFE_PIN_LENGTH)
        {
            ++safe->active_digit;
            safe->direction = direction;
            return SAFE_EVENT_DIGIT_CONFIRMED;
        }

        for (unsigned digit = 0U; digit < SAFE_PIN_LENGTH; ++digit)
        {
            if (safe->digits[digit] != safe->pin[digit])
            {
                safe->state = SAFE_STATE_REJECTED;
                return SAFE_EVENT_REJECTED;
            }
        }
        safe->state = SAFE_STATE_ACCEPTED;
        return SAFE_EVENT_ACCEPTED;
    }

    safe->direction = direction;
    safe->digits[safe->active_digit] =
        (uint8_t)((safe->digits[safe->active_digit] + 1U) % 10U);
    return SAFE_EVENT_DIGIT_CHANGED;
}
