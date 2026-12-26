#ifndef SERVO_ADC_LAB_H
#define SERVO_ADC_LAB_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f411xe.h" /* CMSIS: адреси регістрів і маски бітів. */

/* Частоти таймерів і період оновлення серво. */
#define SYSTICK_HZ         1000U
#define SERVO_TIMER_HZ     1000000U
#define SERVO_PWM_HZ       50U
#define SERVO_UPDATE_MS    (1000U / SERVO_PWM_HZ)

/* Межі імпульсу: калібрування повного ходу серво. */
#define SERVO_MIN_US       500U
#define SERVO_CENTER_US    1500U
#define SERVO_MAX_US       2500U
#define ADC_MAX_VALUE      4095U
#define ADC_AVERAGE_SAMPLES 8U

/* Initialize the clock, polling time base, TIM4 servo output, and ADC1. */
void ServoAdcLab_Init(void);

/* Call continuously from the main loop; each update includes a 20 ms wait. */
void ServoAdcLab_Update(void);

/* Measurement symbols available for debugger watches. */
extern volatile uint16_t adc_raw;
extern volatile uint16_t adc_filtered;
extern volatile uint16_t servo_pulse_us;

#ifdef __cplusplus
}
#endif

#endif /* SERVO_ADC_LAB_H */
