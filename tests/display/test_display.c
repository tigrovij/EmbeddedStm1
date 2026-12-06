#include <assert.h>
#include <stdio.h>

#include "board.h"
#include "display.h"

GPIO_TypeDef test_gpio_a = {0xFFFFU};
GPIO_TypeDef test_gpio_b = {0xFFFFU};
static uint32_t interrupt_mask;

static uint16_t selected_digits(void)
{
    return (uint16_t)(BOARD_DIGIT_PINS & ~test_gpio_a.levels);
}

static uint16_t lit_segments(void)
{
    return (uint16_t)(BOARD_SEGMENT_PINS & ~test_gpio_b.levels);
}

void HAL_GPIO_WritePin(GPIO_TypeDef *port, uint16_t pins, GPIO_PinState state)
{
    if (port == BOARD_SEGMENT_PORT)
    {
        assert((pins & ~BOARD_SEGMENT_PINS) == 0U);
        /* Any segment-bus change requires all digit keys to be off. */
        assert(selected_digits() == 0U);
    }
    else
    {
        assert(port == BOARD_DIGIT_PORT);
        assert((pins & ~BOARD_DIGIT_PINS) == 0U);
    }

    if (state == GPIO_PIN_SET)
    {
        port->levels |= pins;
    }
    else
    {
        port->levels &= (uint16_t)~pins;
    }

    const uint16_t selected = selected_digits();
    assert((selected & (selected - 1U)) == 0U);
}

uint32_t __get_PRIMASK(void)
{
    return interrupt_mask;
}

void __disable_irq(void)
{
    interrupt_mask = 1U;
}

void __set_PRIMASK(uint32_t mask)
{
    interrupt_mask = mask;
}

static void capture_frame(const uint8_t digits[DISPLAY_DIGIT_COUNT],
                          uint16_t segments[DISPLAY_DIGIT_COUNT])
{
    static const uint16_t selects[] =
    {
        BOARD_DIGIT_LEFT_PIN,
        BOARD_DIGIT_MIDDLE_PIN,
        BOARD_DIGIT_RIGHT_PIN,
    };
    display_init();
    display_set_digits(digits);
    for (unsigned digit = 0U; digit < DISPLAY_DIGIT_COUNT; ++digit)
    {
        display_scan_isr();
        assert(selected_digits() == selects[digit]);
        segments[digit] = lit_segments();
    }
}

int main(void)
{
    display_init();
    for (unsigned tick = 0U; tick < 9U; ++tick)
    {
        display_scan_isr();
        assert(selected_digits() == 0U);
        assert(lit_segments() == 0U);
    }

    const uint8_t old_digits[] = {1U, 2U, 3U};
    const uint8_t new_digits[] = {9U, 8U, 7U};
    uint16_t old_segments[DISPLAY_DIGIT_COUNT];
    uint16_t new_segments[DISPLAY_DIGIT_COUNT];
    capture_frame(old_digits, old_segments);
    capture_frame(new_digits, new_segments);
    assert(old_segments[0] == (SEG_B_Pin | SEG_C_Pin));

    /* Publish during an active frame: finish the old frame before switching. */
    display_init();
    display_set_digits(old_digits);
    display_scan_isr();
    assert(lit_segments() == old_segments[0]);
    display_set_digits(new_digits);
    display_scan_isr();
    assert(selected_digits() == BOARD_DIGIT_MIDDLE_PIN);
    assert(lit_segments() == old_segments[1]);
    display_scan_isr();
    assert(selected_digits() == BOARD_DIGIT_RIGHT_PIN);
    assert(lit_segments() == old_segments[2]);
    for (unsigned digit = 0U; digit < DISPLAY_DIGIT_COUNT; ++digit)
    {
        display_scan_isr();
        assert(lit_segments() == new_segments[digit]);
    }

    /* Invalid values and explicit blank must never select their digit. */
    const uint8_t partial[] = {DISPLAY_BLANK, 8U, 42U};
    display_init();
    display_set_digits(partial);
    display_scan_isr();
    assert(selected_digits() == 0U);
    display_scan_isr();
    assert(selected_digits() == BOARD_DIGIT_MIDDLE_PIN);
    assert(lit_segments() == BOARD_SEGMENT_PINS);
    display_scan_isr();
    assert(selected_digits() == 0U);

    display_set_digits(new_digits);
    display_scan_isr();
    interrupt_mask = 1U;
    display_blank();
    assert(interrupt_mask == 1U);
    assert(selected_digits() == 0U);
    assert(lit_segments() == 0U);
    interrupt_mask = 0U;
    display_blank();
    assert(interrupt_mask == 0U);
    for (unsigned tick = 0U; tick < 6U; ++tick)
    {
        display_scan_isr();
        assert(selected_digits() == 0U);
        assert(lit_segments() == 0U);
    }

    assert((test_gpio_a.levels & (uint16_t)~BOARD_DIGIT_PINS)
           == (uint16_t)~BOARD_DIGIT_PINS);
    assert((test_gpio_b.levels & (uint16_t)~BOARD_SEGMENT_PINS)
           == (uint16_t)~BOARD_SEGMENT_PINS);
    puts("Display tests passed: frame coherence, GPIO sequencing, blanking.");
    return 0;
}
