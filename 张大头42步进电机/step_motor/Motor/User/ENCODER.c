#include "ENCODER.h"

void Encoder_Init(void)
{
    HAL_TIM_Encoder_Start(&htim4, TIM_CHANNEL_ALL);
    HAL_TIM_Encoder_Start(&htim2, TIM_CHANNEL_ALL);
}

float Get_Left_Speed(void)
{
    int16_t delta = __HAL_TIM_GET_COUNTER(&htim4);
    __HAL_TIM_SET_COUNTER(&htim4, 0);
    return delta / 408.0f * 0.05f;
}

float Get_Right_Speed(void)
{
    int16_t delta = __HAL_TIM_GET_COUNTER(&htim2);
    __HAL_TIM_SET_COUNTER(&htim2, 0);
    return delta / 408.0f * 0.05f;
}


int Get_Left_Encoder(void)
{
    return __HAL_TIM_GET_COUNTER(&htim4);
}

int Get_Right_Encoder(void)
{
    return __HAL_TIM_GET_COUNTER(&htim2);
}




