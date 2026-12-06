/* Archived bring-up test, excluded from the active firmware build. */
#include "buzzer_test.h"

#include "buzzer.h"
#include "console.h"
#include "display.h"
#include "main.h"

#define BUZZER_COUNTER_HZ 1000000U /* 16 MHz / (CubeMX PSC 15 + 1). */

typedef struct
{
    uint32_t frequency_hz;
    uint32_t duration_ms;
    uint8_t display_code;
    const char *message;
} test_phase_t;

static const test_phase_t phases[] =
{
    {0U, 1000U, 0U, "Buzzer: silent; display 000\r\n"},
    {1000U, 300U, 1U, "Buzzer: 1000 Hz; display 001\r\n"},
    {0U, 700U, 0U, "Buzzer: silent; display 000\r\n"},
    {2000U, 300U, 2U, "Buzzer: 2000 Hz; display 002\r\n"},
    {0U, 2700U, 0U, "Buzzer: silent; display 000\r\n"},
};

static unsigned phase_index;
static uint32_t phase_start_ms;

static void fail(void)
{
    (void)buzzer_set_frequency(0U);
    display_blank();
    Error_Handler();
}

static void report(const char *message)
{
    if (!console_write(message))
    {
        fail();
    }
}

static void begin_phase(void)
{
    const test_phase_t *phase = &phases[phase_index];
    if (!buzzer_set_frequency(phase->frequency_hz))
    {
        fail();
    }
    const uint8_t digits[DISPLAY_DIGIT_COUNT] =
    {
        0U, 0U, phase->display_code,
    };
    display_set_digits(digits);
    report(phase->message);
    phase_start_ms = HAL_GetTick();
}

void buzzer_test_init(UART_HandleTypeDef *uart, TIM_HandleTypeDef *pwm_timer)
{
    display_init();
    console_init(uart);
    if (!buzzer_init(pwm_timer, BUZZER_COUNTER_HZ))
    {
        fail();
    }
    report("\r\nSafe: buzzer hardware test; PIN entry is inactive.\r\n"
           "TIM4 CH4/PB9: 1000 Hz then 2000 Hz, 300 ms each, with pauses.\r\n");
    phase_index = 0U;
    begin_phase();
}

void buzzer_test_process(void)
{
    const uint32_t now_ms = HAL_GetTick();
    if ((uint32_t)(now_ms - phase_start_ms) < phases[phase_index].duration_ms)
    {
        return;
    }
    phase_index = (phase_index + 1U) % (sizeof(phases) / sizeof(phases[0]));
    begin_phase();
}
