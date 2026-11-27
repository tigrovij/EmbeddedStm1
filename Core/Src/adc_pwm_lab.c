#include "adc_pwm_lab.h"
#include "main.h"

extern ADC_HandleTypeDef hadc1;
extern TIM_HandleTypeDef htim1;

/* Keep the lesson's measurement symbols available in the debugger. */
volatile uint16_t adc_value = 0u;
volatile uint8_t adc_ready = 0u;
volatile uint16_t adc_corrected = 0u;

void AdcPwmLab_Init(void)
{
  HAL_NVIC_EnableIRQ(ADC_IRQn);
  HAL_ADC_Start_IT(&hadc1);
  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
  HAL_TIMEx_PWMN_Start(&htim1, TIM_CHANNEL_1);
  __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, 250);
}

void AdcPwmLab_Update(void)
{
  if (adc_ready == 1u)
  {
    adc_corrected = adc_value > 4000 ? 1000 : adc_value / 4;
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_1, adc_corrected);
    adc_ready = 0u;
  }
}

void HAL_ADC_ConvCpltCallback(ADC_HandleTypeDef *hadc)
{
  if (hadc == &hadc1)
  {
    adc_value = hadc1.Instance->DR;
    adc_ready = 1u;
  }
}
