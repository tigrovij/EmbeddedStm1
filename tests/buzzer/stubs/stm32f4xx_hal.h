#ifndef TEST_BUZZER_HAL_H
#define TEST_BUZZER_HAL_H

#include <stdbool.h>
#include <stdint.h>

typedef enum
{
    HAL_OK,
    HAL_ERROR,
} HAL_StatusTypeDef;

typedef struct
{
    uint32_t period;
    uint32_t compare;
    uint32_t counter;
    uint32_t active_period;
    uint32_t active_compare;
    bool enabled;
} TIM_HandleTypeDef;

#define TIM_CHANNEL_4 12U
#define TIM_EVENTSOURCE_UPDATE 1U
#define TIM_FLAG_UPDATE 1U
#define __HAL_TIM_SET_COMPARE(timer, channel, value) ((timer)->compare = (value))
#define __HAL_TIM_SET_AUTORELOAD(timer, value) ((timer)->period = (value))
#define __HAL_TIM_SET_COUNTER(timer, value) ((timer)->counter = (value))
#define __HAL_TIM_CLEAR_FLAG(timer, flag) ((void)(timer), (void)(flag))

HAL_StatusTypeDef HAL_TIM_PWM_Stop(TIM_HandleTypeDef *timer, uint32_t channel);
HAL_StatusTypeDef HAL_TIM_PWM_Start(TIM_HandleTypeDef *timer, uint32_t channel);
HAL_StatusTypeDef HAL_TIM_GenerateEvent(TIM_HandleTypeDef *timer, uint32_t event);

#endif
