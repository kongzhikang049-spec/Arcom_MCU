#include "PWM.h"

void PWM_Init(void)
{
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_1);
    HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_2);
}

void PWM_SetLeft(int16_t pwm)
{

    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_1, pwm);
}

void PWM_SetRight(int16_t pwm)
{

    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, pwm);
}
