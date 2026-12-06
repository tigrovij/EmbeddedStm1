#include <assert.h>
#include <stdio.h>

#include "safe.h"

static void enter_pin(safe_t *safe, const uint8_t digits[SAFE_PIN_LENGTH], int8_t first)
{
    for (unsigned digit = 0U; digit < SAFE_PIN_LENGTH; ++digit)
    {
        if (digit != 0U)
        {
            const int8_t next = (int8_t)-safe->direction;
            assert(safe_rotate(safe, next) == SAFE_EVENT_DIGIT_CONFIRMED);
            assert(safe->digits[digit] == 0U);
        }
        const int8_t direction = (digit == 0U) ? first : safe->direction;
        const unsigned count = (digit == 0U && digits[digit] == 0U)
            ? 10U : digits[digit];
        for (unsigned step = 0U; step < count; ++step)
        {
            assert(safe_rotate(safe, direction) == SAFE_EVENT_DIGIT_CHANGED);
        }
        assert(safe->active_digit == digit);
        assert(safe->digits[digit] == digits[digit]);
        assert(safe->state == SAFE_STATE_ENTRY);
    }
}

int main(void)
{
    safe_t safe;
    /* Every PIN, including 000 and 007, entered in either initial direction. */
    for (unsigned value = 0U; value < 1000U; ++value)
    {
        const uint8_t pin[SAFE_PIN_LENGTH] =
        {
            (uint8_t)(value / 100U),
            (uint8_t)((value / 10U) % 10U),
            (uint8_t)(value % 10U),
        };
        for (int8_t direction = -1; direction <= 1; direction += 2)
        {
            safe_init(&safe, pin);
            enter_pin(&safe, pin, direction);
            assert(safe_rotate(&safe, (int8_t)-safe.direction) == SAFE_EVENT_ACCEPTED);
            assert(safe.state == SAFE_STATE_ACCEPTED);
            assert(safe_rotate(&safe, 1) == SAFE_EVENT_NONE);
            assert(safe_rotate(&safe, -1) == SAFE_EVENT_NONE);
        }
    }

    const uint8_t pin[SAFE_PIN_LENGTH] = {1U, 2U, 3U};
    const uint8_t wrong[SAFE_PIN_LENGTH] = {9U, 8U, 7U};
    safe_init(&safe, pin);
    assert(safe_rotate(&safe, 0) == SAFE_EVENT_NONE);
    assert(safe_rotate(&safe, 2) == SAFE_EVENT_NONE);
    assert(safe.direction == 0);

    /* No prefix rejection or attempt budget: repeated wrong entries work. */
    for (unsigned repeat = 0U; repeat < 12U; ++repeat)
    {
        enter_pin(&safe, wrong, 1);
        assert(safe_rotate(&safe, -1) == SAFE_EVENT_REJECTED);
        assert(safe.state == SAFE_STATE_REJECTED);
        assert(safe_rotate(&safe, -1) == SAFE_EVENT_NONE);
        safe_reset(&safe);
    }
    enter_pin(&safe, pin, -1);
    assert(safe_rotate(&safe, 1) == SAFE_EVENT_ACCEPTED);

    /* Reset clears every position and direction, while keeping the secret. */
    for (unsigned position = 0U; position < SAFE_PIN_LENGTH; ++position)
    {
        safe_reset(&safe);
        assert(safe_rotate(&safe, 1) == SAFE_EVENT_DIGIT_CHANGED);
        for (unsigned digit = 0U; digit < position; ++digit)
        {
            assert(safe_rotate(&safe, (int8_t)-safe.direction)
                   == SAFE_EVENT_DIGIT_CONFIRMED);
            assert(safe_rotate(&safe, safe.direction) == SAFE_EVENT_DIGIT_CHANGED);
        }
        safe_reset(&safe);
        assert(safe.active_digit == 0U);
        assert(safe.direction == 0);
        assert(safe.state == SAFE_STATE_ENTRY);
        for (unsigned digit = 0U; digit < SAFE_PIN_LENGTH; ++digit)
        {
            assert(safe.digits[digit] == 0U);
            assert(safe.pin[digit] == pin[digit]);
        }
    }

    /* Overflow on any position wraps to zero and does not confirm it. */
    for (unsigned digit = 0U; digit < SAFE_PIN_LENGTH; ++digit)
    {
        const int8_t direction = (digit == 0U) ? 1 : (int8_t)-safe.direction;
        if (digit != 0U)
        {
            assert(safe_rotate(&safe, direction) == SAFE_EVENT_DIGIT_CONFIRMED);
        }
        for (unsigned step = 0U; step < 10U; ++step)
        {
            assert(safe_rotate(&safe, direction) == SAFE_EVENT_DIGIT_CHANGED);
        }
        assert(safe.digits[digit] == 0U);
        assert(safe.active_digit == digit);
    }

    puts("Safe tests passed: 2000 valid entries, reversals, zeroes, reset, unlimited retries.");
    return 0;
}
