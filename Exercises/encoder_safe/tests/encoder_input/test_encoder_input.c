#include <assert.h>
#include <stdio.h>

#include "encoder_input.h"

int main(void)
{
    encoder_input_t input;
    encoder_input_init(&input, 65534U, false, 0U);
    assert(encoder_input_update(&input, 65535U, false, 1U).delta_counts == 1);
    assert(encoder_input_update(&input, 0U, false, 2U).delta_counts == 1);
    assert(encoder_input_update(&input, 65535U, false, 3U).delta_counts == -1);
    assert(encoder_input_update(&input, 65531U, false, 4U).delta_counts == -4);

    encoder_input_init(&input, 0U, false, 0U);
    int32_t movement = 0;
    movement += encoder_input_update(&input, 1U, false, 1U).delta_counts;
    movement += encoder_input_update(&input, 0U, false, 2U).delta_counts;
    movement += encoder_input_update(&input, 2U, false, 3U).delta_counts;
    movement += encoder_input_update(&input, 0U, false, 4U).delta_counts;
    assert(movement == 0);
    assert(input.partial_counts == 0);

    /* One physical detent may arrive in four separate polls. */
    encoder_input_init(&input, 0U, false, 0U);
    for (uint16_t count = 1U; count <= 4U; ++count)
    {
        const encoder_events_t event = encoder_input_update(&input, count, false, count);
        assert(event.delta_steps == ((count == 4U) ? 1 : 0));
    }
    assert(encoder_input_update(&input, 3U, false, 5U).delta_steps == 0);
    assert(encoder_input_update(&input, 4U, false, 6U).delta_steps == 0);
    assert(encoder_input_update(&input, 8U, false, 7U).delta_steps == 1);

    encoder_input_init(&input, 0U, false, 0U);
    assert(encoder_input_update(&input, 1U, false, 1U).delta_steps == 0);
    assert(encoder_input_update(&input, 2U, false, 2U).delta_steps == 0);
    assert(encoder_input_update(&input, 1U, false, 3U).delta_steps == 0);
    assert(encoder_input_update(&input, 0U, false, 4U).delta_steps == 0);
    assert(input.partial_counts == 0);

    /* Negative partial counts must not be converted to unsigned values. */
    encoder_input_init(&input, 0U, false, 0U);
    assert(encoder_input_update(&input, 65535U, false, 1U).delta_steps == 0);
    assert(encoder_input_update(&input, 65534U, false, 2U).delta_steps == 0);
    assert(encoder_input_update(&input, 65533U, false, 3U).delta_steps == 0);
    assert(encoder_input_update(&input, 65532U, false, 4U).delta_steps == -1);

    encoder_input_init(&input, 0U, false, 0U);
    assert(encoder_input_update(&input, 12U, false, 1U).delta_steps == 3);
    assert(encoder_input_update(&input, 65532U, false, 2U).delta_steps == -4);

    encoder_input_init(&input, 7U, false, 100U);
    assert(encoder_input_update(&input, 7U, true, 101U).button == ENCODER_BUTTON_NONE);
    assert(encoder_input_update(&input, 7U, false, 105U).button == ENCODER_BUTTON_NONE);
    assert(encoder_input_update(&input, 7U, true, 108U).button == ENCODER_BUTTON_NONE);
    assert(encoder_input_update(&input, 7U, true, 127U).button == ENCODER_BUTTON_NONE);
    assert(encoder_input_update(&input, 7U, true, 128U).button == ENCODER_BUTTON_PRESSED);
    assert(input.stable_pressed);
    assert(encoder_input_update(&input, 7U, true, 200U).button == ENCODER_BUTTON_NONE);
    assert(encoder_input_update(&input, 7U, true, 1000U).button == ENCODER_BUTTON_NONE);

    assert(encoder_input_update(&input, 7U, false, 1001U).button == ENCODER_BUTTON_NONE);
    assert(encoder_input_update(&input, 7U, true, 1005U).button == ENCODER_BUTTON_NONE);
    assert(encoder_input_update(&input, 7U, false, 1010U).button == ENCODER_BUTTON_NONE);
    assert(encoder_input_update(&input, 7U, false, 1029U).button == ENCODER_BUTTON_NONE);
    assert(encoder_input_update(&input, 7U, false, 1030U).button == ENCODER_BUTTON_RELEASED);
    assert(!input.stable_pressed);

    /* Time rollover must not shorten the debounce interval. */
    encoder_input_init(&input, 0U, false, UINT32_MAX - 10U);
    assert(encoder_input_update(&input, 0U, true, UINT32_MAX - 5U).button
           == ENCODER_BUTTON_NONE);
    assert(encoder_input_update(&input, 0U, true, 13U).button == ENCODER_BUTTON_NONE);
    assert(encoder_input_update(&input, 0U, true, 14U).button == ENCODER_BUTTON_PRESSED);

    /* A held button at boot is not a new press; it must first be released. */
    encoder_input_init(&input, 0U, true, 0U);
    assert(encoder_input_update(&input, 0U, true, 100U).button == ENCODER_BUTTON_NONE);
    assert(encoder_input_update(&input, 0U, false, 110U).button == ENCODER_BUTTON_NONE);
    assert(encoder_input_update(&input, 0U, false, 130U).button == ENCODER_BUTTON_RELEASED);

    /* Rotation and a debounced button edge can arrive in the same poll. */
    encoder_input_init(&input, 42U, false, 0U);
    (void)encoder_input_update(&input, 42U, true, 1U);
    const encoder_events_t simultaneous = encoder_input_update(&input, 46U, true, 21U);
    assert(simultaneous.delta_counts == 4);
    assert(simultaneous.button == ENCODER_BUTTON_PRESSED);

    /* A reset discards partial and pending motion, but keeps button debounce. */
    encoder_input_init(&input, 0U, false, 0U);
    (void)encoder_input_update(&input, 2U, true, 1U);
    encoder_input_clear_motion(&input, 42U);
    assert(input.partial_counts == 0);
    assert(encoder_input_update(&input, 42U, true, 21U).button
           == ENCODER_BUTTON_PRESSED);
    encoder_input_clear_motion(&input, 50U);
    const encoder_events_t held = encoder_input_update(&input, 50U, true, 100U);
    assert(held.button == ENCODER_BUTTON_NONE);
    assert(held.delta_steps == 0);
    assert(encoder_input_update(&input, 54U, true, 101U).delta_steps == 1);

    puts("Encoder input tests passed: detents, partial reversals, counter wrap, button, reset.");
    return 0;
}
