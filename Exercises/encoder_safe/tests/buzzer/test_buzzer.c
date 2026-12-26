#include <assert.h>
#include <stddef.h>
#include <stdio.h>

#include "buzzer.h"

static bool fail_start;
static bool fail_update;

HAL_StatusTypeDef HAL_TIM_PWM_Stop(TIM_HandleTypeDef *timer, uint32_t channel)
{
    assert(channel == TIM_CHANNEL_4);
    timer->enabled = false;
    return HAL_OK;
}

HAL_StatusTypeDef HAL_TIM_PWM_Start(TIM_HandleTypeDef *timer, uint32_t channel)
{
    assert(channel == TIM_CHANNEL_4 && !timer->enabled);
    if (fail_start)
    {
        return HAL_ERROR;
    }
    timer->enabled = true;
    return HAL_OK;
}

HAL_StatusTypeDef HAL_TIM_GenerateEvent(TIM_HandleTypeDef *timer, uint32_t event)
{
    assert(event == TIM_EVENTSOURCE_UPDATE && !timer->enabled);
    assert(timer->counter == 0U);
    if (fail_update)
    {
        return HAL_ERROR;
    }
    timer->active_period = timer->period;
    timer->active_compare = timer->compare;
    return HAL_OK;
}

int main(void)
{
    TIM_HandleTypeDef timer = {.period = 999U};
    assert(!buzzer_set_frequency(1000U));
    assert(!buzzer_init(NULL, 1000000U));
    assert(!buzzer_init(&timer, 0U));
    assert(buzzer_init(&timer, 1000000U));
    assert(timer.enabled && timer.active_compare == 0U);

    assert(buzzer_set_frequency(1000U));
    assert(timer.active_period == 999U && timer.active_compare == 500U);
    assert(buzzer_set_frequency(2000U));
    assert(timer.active_period == 499U && timer.active_compare == 250U);
    assert(buzzer_set_frequency(0U));
    assert(timer.enabled && timer.active_compare == 0U);

    /* Timer bounds, including non-divisor frequencies and silent failure. */
    assert(buzzer_set_frequency(16U));
    assert(timer.active_period == 62499U && timer.active_compare == 31250U);
    assert(!buzzer_set_frequency(15U));
    assert(!timer.enabled && timer.compare == 0U);
    assert(buzzer_set_frequency(500000U));
    assert(timer.active_period == 1U && timer.active_compare == 1U);
    assert(!buzzer_set_frequency(500001U));
    assert(!timer.enabled);
    assert(!buzzer_set_frequency(UINT32_MAX));
    assert(buzzer_set_frequency(523U));
    assert(timer.active_period == 1911U && timer.active_compare == 956U);

    fail_update = true;
    assert(!buzzer_set_frequency(1000U));
    assert(!timer.enabled);
    fail_update = false;
    assert(buzzer_set_frequency(0U));
    fail_start = true;
    assert(!buzzer_set_frequency(1000U));
    assert(!timer.enabled);
    fail_start = false;
    assert(buzzer_set_frequency(0U));
    assert(timer.active_compare == 0U);

    puts("Buzzer tests passed: frequency, duty, preload, mute, timer bounds, HAL failures.");
    return 0;
}
