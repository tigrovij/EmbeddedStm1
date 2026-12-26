#include "audio_player_app.h"

#include "audio_player.h"
#include "buzzer.h"
#include "main.h"

/* Ноти й паузи задані цілим числом тіків по 50 мс. */
static const audio_note_t demo_notes[] =
{
    {1047U, 4U}, /* C6, 200 мс. */
    {0U, 1U},
    {1319U, 4U}, /* E6, 200 мс. */
    {0U, 1U},
    {1568U, 4U}, /* G6, 200 мс. */
    {0U, 1U},
    {2093U, 8U}, /* C7, 400 мс. */
    {0U, 40U},  /* Пауза 2 с перед повторенням. */
};

static volatile uint32_t tick_count;
static uint32_t processed_tick;

static void fail(void)
{
    (void)buzzer_set_frequency(0U);
    Error_Handler();
}

static void play_demo(uint32_t now_tick)
{
    if (!audio_player_play(demo_notes,
                           sizeof(demo_notes) / sizeof(demo_notes[0]), now_tick))
    {
        fail();
    }
}

void audio_player_app_init(TIM_HandleTypeDef *buzzer_timer)
{
    tick_count = 0U;
    processed_tick = 0U;
    if (!buzzer_init(buzzer_timer, 1000000U)
        || !audio_player_init(buzzer_set_frequency))
    {
        fail();
    }
    play_demo(0U);
}

void audio_player_app_tick_isr(void)
{
    ++tick_count;
}

void audio_player_app_process(void)
{
    const uint32_t now_tick = tick_count;
    if (now_tick == processed_tick)
    {
        return;
    }
    processed_tick = now_tick;
    if (!audio_player_process(now_tick))
    {
        fail();
    }
    if (!audio_player_is_playing())
    {
        play_demo(now_tick);
    }
}
