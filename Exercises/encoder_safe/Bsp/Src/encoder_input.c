#include "encoder_input.h"

/* Запам'ятовує початковий відлік, стан кнопки й час для подальшого опитування. */
void encoder_input_init(encoder_input_t *input, uint16_t counter,
                        bool pressed, uint32_t now_ms)
{
    input->previous_counter = counter;
    input->partial_counts = 0;
    input->raw_pressed = pressed;
    input->stable_pressed = pressed;
    input->raw_change_ms = now_ms;
}

/* Відкидає накопичений рух, зберігаючи стан обробки кнопки. */
void encoder_input_clear_motion(encoder_input_t *input, uint16_t counter)
{
    input->previous_counter = counter;
    input->partial_counts = 0;
}

/* Перетворює відліки на клацання та формує події кнопки з усуненням брязкоту. */
encoder_events_t encoder_input_update(encoder_input_t *input, uint16_t counter,
                                      bool pressed, uint32_t now_ms)
{
    const uint16_t difference = (uint16_t)(counter - input->previous_counter);
    encoder_events_t events =
    {
        .delta_counts = (difference < 0x8000U)
            ? (int32_t)difference : (int32_t)difference - 65536,
        .delta_steps = 0,
        .button = ENCODER_BUTTON_NONE,
    };
    input->previous_counter = counter;

    /* Keep partial transitions so a short reversal cancels, rather than
     * confirming the next PIN digit. Division is signed and truncates to 0. */
    input->partial_counts += events.delta_counts;
    events.delta_steps = input->partial_counts / (int32_t)ENCODER_COUNTS_PER_DETENT;
    input->partial_counts %= (int32_t)ENCODER_COUNTS_PER_DETENT;

    if (pressed != input->raw_pressed)
    {
        input->raw_pressed = pressed;
        input->raw_change_ms = now_ms;
    }

    if (input->stable_pressed != input->raw_pressed
        && (uint32_t)(now_ms - input->raw_change_ms) >= ENCODER_BUTTON_DEBOUNCE_MS)
    {
        input->stable_pressed = input->raw_pressed;
        events.button = input->stable_pressed
            ? ENCODER_BUTTON_PRESSED : ENCODER_BUTTON_RELEASED;
    }

    return events;
}
