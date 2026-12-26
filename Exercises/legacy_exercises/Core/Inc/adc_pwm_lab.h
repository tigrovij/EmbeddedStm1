#ifndef ADC_PWM_LAB_H
#define ADC_PWM_LAB_H

/* Call after CubeMX has initialized ADC1 and TIM1. */
void AdcPwmLab_Init(void);

/* Call continuously from the main loop. */
void AdcPwmLab_Update(void);

#endif /* ADC_PWM_LAB_H */
