#ifndef SAFE_CONFIG_H
#define SAFE_CONFIG_H

/* Training PIN only; initial zeroes are supported. */
#define SAFE_CONFIG_PIN {1U, 2U, 3U}
#define SAFE_ACTIVE_BLINK_MS 500U
/* APB1 timer clock 16 MHz / (TIM4 PSC 15 + 1), configured in CubeMX. */
#define SAFE_BUZZER_COUNTER_HZ 1000000U

#endif
