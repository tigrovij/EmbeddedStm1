#include "display.h"

#include "board.h"

/* Logical bits 0..6 correspond to segments a..g; 1 means lit. */
static const uint8_t digit_patterns[10] =
{
    0x3FU, /* 0: a b c d e f */
    0x06U, /* 1: b c */
    0x5BU, /* 2: a b d e g */
    0x4FU, /* 3: a b c d g */
    0x66U, /* 4: b c f g */
    0x6DU, /* 5: a c d f g */
    0x7DU, /* 6: a c d e f g */
    0x07U, /* 7: a b c */
    0x7FU, /* 8: a b c d e f g */
    0x6FU, /* 9: a b c d f g */
};

static const uint16_t segment_pins[7] =
{
    SEG_A_Pin,
    SEG_B_Pin,
    SEG_C_Pin,
    SEG_D_Pin,
    SEG_E_Pin,
    SEG_F_Pin,
    SEG_G_Pin,
};

static const uint16_t digit_pins[DISPLAY_DIGIT_COUNT] =
{
    BOARD_DIGIT_LEFT_PIN,
    BOARD_DIGIT_MIDDLE_PIN,
    BOARD_DIGIT_RIGHT_PIN,
};

/* One aligned 32-bit store publishes all three segment patterns atomically.
 * The ISR latches this word only at the start of a complete scan frame. */
static volatile uint32_t requested_frame;
static volatile uint32_t scan_frame;
static volatile uint8_t scan_digit;

/* Очищає кадр і гасить усі індикатори перед початком сканування. */
void display_init(void)
{
    display_blank();
}

/* Негайно гасить індикатори й очищає обидва кадрові буфери. */
void display_blank(void)
{
    const uint32_t previous_mask = __get_PRIMASK();
    __disable_irq();

    requested_frame = 0U;
    scan_frame = 0U;
    scan_digit = 0U;
    HAL_GPIO_WritePin(BOARD_DIGIT_PORT, BOARD_DIGIT_PINS, GPIO_PIN_SET);
    HAL_GPIO_WritePin(BOARD_SEGMENT_PORT, BOARD_SEGMENT_PINS, GPIO_PIN_SET);

    __set_PRIMASK(previous_mask);
}

/* Кодує три цифри в новий кадр для наступного циклу сканування. */
void display_set_digits(const uint8_t digits[DISPLAY_DIGIT_COUNT])
{
    uint32_t frame = 0U;
    for (unsigned digit = 0U; digit < DISPLAY_DIGIT_COUNT; ++digit)
    {
        if (digits[digit] < 10U)
        {
            frame |= (uint32_t)digit_patterns[digits[digit]] << (digit * 8U);
        }
    }

    requested_frame = frame;
}

/* Перемикає одну позицію дисплея за викликом переривання TIM2. */
void display_scan_isr(void)
{
    /* Never change the segment bus while a digit is selected. */
    HAL_GPIO_WritePin(BOARD_DIGIT_PORT, BOARD_DIGIT_PINS, GPIO_PIN_SET);
    HAL_GPIO_WritePin(BOARD_SEGMENT_PORT, BOARD_SEGMENT_PINS, GPIO_PIN_SET);

    const uint8_t digit = scan_digit;
    if (digit == 0U)
    {
        scan_frame = requested_frame;
    }

    const uint8_t pattern = (uint8_t)((scan_frame >> (digit * 8U)) & 0x7FU);
    uint16_t active_pins = 0U;
    for (unsigned segment = 0U; segment < 7U; ++segment)
    {
        if ((pattern & (1U << segment)) != 0U)
        {
            active_pins |= segment_pins[segment];
        }
    }

    if (active_pins != 0U)
    {
        HAL_GPIO_WritePin(BOARD_SEGMENT_PORT, active_pins, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(BOARD_DIGIT_PORT, digit_pins[digit], GPIO_PIN_RESET);
    }

    scan_digit = (uint8_t)((digit + 1U) % DISPLAY_DIGIT_COUNT);
}
