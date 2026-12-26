#ifndef TEST_SAFE_APP_HAL_H
#define TEST_SAFE_APP_HAL_H

#include "../../display/stubs/stm32f4xx_hal.h"

#define GPIO_PIN_0 (1U << 0)

struct TIM_HandleTypeDef
{
    uint16_t counter;
};

typedef struct
{
    unsigned unused;
} UART_HandleTypeDef;

#define __HAL_TIM_GET_COUNTER(timer) ((timer)->counter)

uint32_t HAL_GetTick(void);
GPIO_PinState HAL_GPIO_ReadPin(GPIO_TypeDef *port, uint16_t pin);

#endif
