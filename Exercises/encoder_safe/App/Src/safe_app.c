#include "safe_app.h"

#include "board.h"
#include "buzzer.h"
#include "console.h"
#include "display.h"
#include "encoder_input.h"
#include "main.h"
#include "melody.h"
#include "safe.h"
#include "safe_config.h"

#define INPUT_SAMPLE_INTERVAL_MS 1U

_Static_assert(SAFE_PIN_LENGTH == DISPLAY_DIGIT_COUNT, "PIN must fit display");

static const uint8_t configured_pin[SAFE_PIN_LENGTH] = SAFE_CONFIG_PIN;
static TIM_HandleTypeDef *input_timer;
static encoder_input_t input;
static safe_t safe;
static uint32_t last_sample_ms;
static uint32_t phase_start_ms;

/* Повертає сирий стан кнопки: натискання відповідає низькому рівню входу. */
static bool button_pressed(void)
{
    return HAL_GPIO_ReadPin(BOARD_ENCODER_BUTTON_PORT,
                            BOARD_ENCODER_BUTTON_PIN) == GPIO_PIN_RESET;
}

/* Вимикає звук і дисплей та передає керування обробнику помилок. */
static void fail(void)
{
    (void)buzzer_set_frequency(0U);
    display_blank();
    Error_Handler();
}

/* Надсилає повідомлення в UART або зупиняє роботу при помилці передавання. */
static void report(const char *message)
{
    if (!console_write(message))
    {
        fail();
    }
}

/* Формує кадр дисплея з урахуванням активної цифри, блимання та результату. */
static void show_entry(uint32_t now_ms)
{
    uint8_t digits[DISPLAY_DIGIT_COUNT];
    const bool blink_visible =
        ((uint32_t)(now_ms - phase_start_ms) / SAFE_ACTIVE_BLINK_MS) % 2U == 0U;

    for (unsigned digit = 0U; digit < DISPLAY_DIGIT_COUNT; ++digit)
    {
        if (safe.state == SAFE_STATE_ENTRY)
        {
            digits[digit] = (digit < safe.active_digit
                || (digit == safe.active_digit && blink_visible))
                ? safe.digits[digit] : DISPLAY_BLANK;
        }
        else
        {
            /* Accepted PIN stays lit; a rejected PIN blinks together. */
            digits[digit] = (safe.state == SAFE_STATE_ACCEPTED || blink_visible)
                ? safe.digits[digit] : DISPLAY_BLANK;
        }
    }
    display_set_digits(digits);
}

/* Зупиняє мелодію, очищає введення й починає новий рядок PIN. */
static void restart_entry(uint32_t now_ms)
{
    if (!melody_stop())
    {
        fail();
    }
    safe_reset(&safe);
    encoder_input_clear_motion(&input, (uint16_t)__HAL_TIM_GET_COUNTER(input_timer));
    phase_start_ms = now_ms;
    report("PIN: 0");
}

/* Оновлює UART після події введення та запускає мелодію результату. */
static void report_event(safe_event_t event, uint32_t now_ms)
{
    if (event == SAFE_EVENT_DIGIT_CHANGED)
    {
        const char update[] =
        {
            '\b', (char)('0' + safe.digits[safe.active_digit]), '\0',
        };
        report(update);
    }
    else if (event == SAFE_EVENT_DIGIT_CONFIRMED)
    {
        report("0");
    }
    else if (event == SAFE_EVENT_ACCEPTED || event == SAFE_EVENT_REJECTED)
    {
        report(event == SAFE_EVENT_ACCEPTED
            ? "\r\nPIN accepted.\r\n" : "\r\nWrong PIN.\r\n");
        if (!melody_play(event == SAFE_EVENT_ACCEPTED
                         ? MELODY_SUCCESS : MELODY_ERROR, now_ms))
        {
            fail();
        }
        /* Further detents from this poll must not leak into the next entry. */
        encoder_input_clear_motion(&input,
                                   (uint16_t)__HAL_TIM_GET_COUNTER(input_timer));
    }
    if (event != SAFE_EVENT_NONE)
    {
        phase_start_ms = now_ms;
    }
}

/* Ініціалізує модулі сейфа з налаштованою периферією та починає введення. */
void safe_app_init(UART_HandleTypeDef *console_uart, TIM_HandleTypeDef *encoder_timer,
                   TIM_HandleTypeDef *buzzer_timer)
{
    display_init();
    console_init(console_uart);
    if (!buzzer_init(buzzer_timer, SAFE_BUZZER_COUNTER_HZ)
        || !melody_init(buzzer_set_frequency))
    {
        fail();
    }
    input_timer = encoder_timer;
    safe_init(&safe, configured_pin);
    const uint32_t now_ms = HAL_GetTick();
    encoder_input_init(&input, (uint16_t)__HAL_TIM_GET_COUNTER(input_timer),
                        button_pressed(), now_ms);
    last_sample_ms = now_ms;
    report("\r\nSafe: three-digit PIN\r\n"
           "Either initial direction; each detent increments 0..9 cyclically.\r\n"
           "Reverse to advance; reverse on digit 3 to check the PIN.\r\n"
           "Button resets the entry. No attempt limit.\r\n"
           "Success/error melodies enabled; a new entry follows the melody.\r\n");
    restart_entry(now_ms);
    show_entry(now_ms);
}

/* Опитує енкодер і кнопку, обробляє PIN та оновлює звук і дисплей. */
void safe_app_process(void)
{
    const uint32_t now_ms = HAL_GetTick();
    if ((uint32_t)(now_ms - last_sample_ms) < INPUT_SAMPLE_INTERVAL_MS)
    {
        return;
    }
    last_sample_ms = now_ms;

    const encoder_events_t events = encoder_input_update(&input,
        (uint16_t)__HAL_TIM_GET_COUNTER(input_timer), button_pressed(), now_ms);

    /* A debounced reset wins over rotation in the same sample. A held button
     * emits only one reset, including when it spans the result window. */
    if (events.button == ENCODER_BUTTON_PRESSED)
    {
        report("\r\nEntry reset.\r\n");
        restart_entry(now_ms);
    }
    else if (safe.state != SAFE_STATE_ENTRY)
    {
        if (!melody_process(now_ms))
        {
            fail();
        }
        if (!melody_is_playing())
        {
            restart_entry(now_ms);
        }
    }
    else
    {
        const int8_t direction = (events.delta_steps > 0) ? 1 : -1;
        int32_t remaining = events.delta_steps;
        while (remaining != 0)
        {
            const safe_event_t event = safe_rotate(&safe, direction);
            report_event(event, now_ms);
            remaining -= direction;
            if (safe.state != SAFE_STATE_ENTRY)
            {
                break;
            }
        }
    }
    show_entry(now_ms);
}
