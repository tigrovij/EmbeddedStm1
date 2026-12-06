#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#include "board.h"
#include "buzzer.h"
#include "console.h"
#include "display.h"
#include "melody.h"
#include "safe_app.h"
#include "safe_config.h"

#define TEST_MELODY_DURATION_MS 1100U

GPIO_TypeDef test_gpio_a;
GPIO_TypeDef test_gpio_b;
static TIM_HandleTypeDef timer;
static TIM_HandleTypeDef pwm_timer;
static uint32_t tone_frequency;
static UART_HandleTypeDef uart;
static uint32_t now_ms;
static bool pressed;
static uint8_t shown[DISPLAY_DIGIT_COUNT];
static char log_text[16384];

uint32_t HAL_GetTick(void)
{
    return now_ms;
}

GPIO_PinState HAL_GPIO_ReadPin(GPIO_TypeDef *port, uint16_t pin)
{
    assert(port == BOARD_ENCODER_BUTTON_PORT && pin == BOARD_ENCODER_BUTTON_PIN);
    return pressed ? GPIO_PIN_RESET : GPIO_PIN_SET;
}

void console_init(UART_HandleTypeDef *handle)
{
    assert(handle == &uart);
}

bool console_write(const char *message)
{
    assert(strlen(log_text) + strlen(message) < sizeof(log_text));
    strcat(log_text, message);
    return true;
}

void display_init(void)
{
    display_blank();
}

void display_blank(void)
{
    memset(shown, DISPLAY_BLANK, sizeof(shown));
}

void display_set_digits(const uint8_t digits[DISPLAY_DIGIT_COUNT])
{
    memcpy(shown, digits, sizeof(shown));
}

void Error_Handler(void)
{
    assert(false);
}

bool buzzer_init(TIM_HandleTypeDef *handle, uint32_t counter_hz)
{
    assert(handle == &pwm_timer && counter_hz == SAFE_BUZZER_COUNTER_HZ);
    tone_frequency = 0U;
    return true;
}

bool buzzer_set_frequency(uint32_t frequency_hz)
{
    tone_frequency = frequency_hz;
    return true;
}

static void start(uint32_t at_ms)
{
    now_ms = at_ms;
    timer.counter = 0U;
    pressed = false;
    log_text[0] = '\0';
    safe_app_init(&uart, &timer, &pwm_timer);
}

static void sample(uint32_t elapsed_ms, int counts)
{
    now_ms += elapsed_ms;
    timer.counter = (uint16_t)(timer.counter + counts);
    safe_app_process();
}

static void frame(uint8_t left, uint8_t middle, uint8_t right)
{
    assert(shown[0] == left && shown[1] == middle && shown[2] == right);
}

static unsigned occurrences(const char *message)
{
    unsigned count = 0U;
    const char *next = log_text;
    while ((next = strstr(next, message)) != NULL)
    {
        ++count;
        next += strlen(message);
    }
    return count;
}

int main(void)
{
    start(100U);
    frame(0U, DISPLAY_BLANK, DISPLAY_BLANK);
    sample(SAFE_ACTIVE_BLINK_MS, 0);
    frame(DISPLAY_BLANK, DISPLAY_BLANK, DISPLAY_BLANK);
    sample(SAFE_ACTIVE_BLINK_MS, 0);
    frame(0U, DISPLAY_BLANK, DISPLAY_BLANK);

    sample(1U, 4);
    frame(1U, DISPLAY_BLANK, DISPLAY_BLANK);
    sample(1U, -4);
    frame(1U, 0U, DISPLAY_BLANK);
    sample(1U, -8);
    frame(1U, 2U, DISPLAY_BLANK);
    sample(1U, 4);
    frame(1U, 2U, 0U);
    sample(1U, 12);
    frame(1U, 2U, 3U);
    /* Only one submission from a batch of four reverse detents. */
    sample(1U, -16);
    assert(occurrences("PIN accepted.") == 1U);
    assert(melody_is_playing() && tone_frequency == 1047U);
    frame(1U, 2U, 3U);
    assert(strstr(log_text, "PIN: 0\b10\b1\b20\b1\b2\b3\r\nPIN accepted.") != NULL);
    sample(1U, 12);
    sample(TEST_MELODY_DURATION_MS - 2U, 0);
    frame(1U, 2U, 3U);
    sample(1U, 0);
    frame(0U, DISPLAY_BLANK, DISPLAY_BLANK);
    assert(!melody_is_playing() && tone_frequency == 0U);
    sample(1U, 0);
    frame(0U, DISPLAY_BLANK, DISPLAY_BLANK);

    /* Wrong PIN, then automatic restart; result timing works across wrap. */
    start(UINT32_MAX - 100U);
    sample(1U, -8);
    sample(1U, 4);
    sample(1U, 8);
    sample(1U, -4);
    sample(1U, -12);
    sample(1U, 4);
    assert(occurrences("Wrong PIN.") == 1U);
    assert(melody_is_playing() && tone_frequency == 1109U);
    frame(2U, 2U, 3U);
    sample(SAFE_ACTIVE_BLINK_MS, 0);
    frame(DISPLAY_BLANK, DISPLAY_BLANK, DISPLAY_BLANK);
    sample(TEST_MELODY_DURATION_MS - SAFE_ACTIVE_BLINK_MS, 0);
    frame(0U, DISPLAY_BLANK, DISPLAY_BLANK);

    /* Reset wins over simultaneous rotation and preserves a held button. */
    sample(1U, 4);
    pressed = true;
    sample(1U, 0);
    sample(20U, -4);
    frame(0U, DISPLAY_BLANK, DISPLAY_BLANK);
    assert(occurrences("Entry reset.") == 1U);
    sample(2000U, 0);
    assert(occurrences("Entry reset.") == 1U);
    sample(1U, -4);
    frame(1U, DISPLAY_BLANK, DISPLAY_BLANK);
    pressed = false;
    sample(1U, 0);
    sample(20U, 0);
    assert(occurrences("Entry reset.") == 1U);

    /* A button during the error melody cancels sound and clears partial input. */
    start(100U);
    sample(1U, 4);
    sample(1U, -4);
    sample(1U, 4);
    sample(1U, -4);
    assert(melody_is_playing() && tone_frequency != 0U);
    pressed = true;
    sample(1U, 0);
    sample(20U, 2);
    frame(0U, DISPLAY_BLANK, DISPLAY_BLANK);
    assert(!melody_is_playing() && tone_frequency == 0U);
    sample(2000U, 0);
    assert(occurrences("Entry reset.") == 1U);
    sample(1U, -4);
    frame(1U, DISPLAY_BLANK, DISPLAY_BLANK);

    puts("Safe app tests passed: display, UART, batches, melody completion/cancel, reset priority.");
    return 0;
}
