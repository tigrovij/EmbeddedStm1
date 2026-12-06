#include "buzzer.h"

#include <stddef.h>

static TIM_HandleTypeDef *sound_timer;
static uint32_t timer_counter_hz;

/* Прив'язує TIM4 і частоту його лічильника та запускає беззвучний PWM. */
bool buzzer_init(TIM_HandleTypeDef *timer, uint32_t counter_hz)
{
    if (timer == NULL || counter_hz == 0U)
    {
        return false;
    }
    sound_timer = timer;
    timer_counter_hz = counter_hz;
    return buzzer_set_frequency(0U);
}

/* Задає частоту PWM із заповненням близько 50%; нуль вимикає звук. */
bool buzzer_set_frequency(uint32_t frequency_hz)
{
    if (sound_timer == NULL)
    {
        return false;
    }
    const uint32_t ticks = (frequency_hz == 0U)
        ? 0U : timer_counter_hz / frequency_hz;

    /* Stop the channel before changing its buffered period/duty. This also
     * returns the HAL channel state to READY for the next PWM_Start call. */
    if (HAL_TIM_PWM_Stop(sound_timer, TIM_CHANNEL_4) != HAL_OK)
    {
        return false;
    }
    __HAL_TIM_SET_COMPARE(sound_timer, TIM_CHANNEL_4, 0U);
    if (frequency_hz != 0U)
    {
        /* TIM4 is 16-bit; a PWM period needs at least two counter ticks. */
        if (ticks < 2U || ticks > 65536U)
        {
            return false;
        }
        __HAL_TIM_SET_AUTORELOAD(sound_timer, ticks - 1U);
        __HAL_TIM_SET_COMPARE(sound_timer, TIM_CHANNEL_4, ticks / 2U);
    }
    __HAL_TIM_SET_COUNTER(sound_timer, 0U);

    /* Latch both preloads now, including CCR=0 when muting. No timer IRQ is
     * enabled. Only then reconnect the channel to its GPIO and start it. */
    if (HAL_TIM_GenerateEvent(sound_timer, TIM_EVENTSOURCE_UPDATE) != HAL_OK)
    {
        return false;
    }
    __HAL_TIM_CLEAR_FLAG(sound_timer, TIM_FLAG_UPDATE);
    return HAL_TIM_PWM_Start(sound_timer, TIM_CHANNEL_4) == HAL_OK;
}
