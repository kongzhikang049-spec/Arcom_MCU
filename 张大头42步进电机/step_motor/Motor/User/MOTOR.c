#include "Motor.h"

// 左电机方向引脚
#define AIN1_PIN      GPIO_PIN_12
#define AIN1_PORT     GPIOD
#define AIN2_PIN      GPIO_PIN_13
#define AIN2_PORT     GPIOD

// 右电机方向引脚
#define BIN1_PIN      GPIO_PIN_14
#define BIN1_PORT     GPIOD
#define BIN2_PIN      GPIO_PIN_15
#define BIN2_PORT     GPIOD



// 左电机：speed正负控制方向
void Motor_SetLeft(int16_t speed)
{
    if(speed >= 0)
    {
        HAL_GPIO_WritePin(AIN1_PORT, AIN1_PIN, GPIO_PIN_SET);
        HAL_GPIO_WritePin(AIN2_PORT, AIN2_PIN, GPIO_PIN_RESET);
        PWM_SetLeft(speed);
    }
		else
		{
        HAL_GPIO_WritePin(AIN1_PORT, AIN1_PIN, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(AIN2_PORT, AIN2_PIN, GPIO_PIN_SET);
        PWM_SetLeft(-speed);
    }
}

// 右电机
void Motor_SetRight(int16_t speed)
{
    if(speed >=0)
    {
        HAL_GPIO_WritePin(BIN1_PORT, BIN1_PIN, GPIO_PIN_SET);
        HAL_GPIO_WritePin(BIN2_PORT, BIN2_PIN, GPIO_PIN_RESET);
        PWM_SetRight(speed);
    }
		else
		{
        HAL_GPIO_WritePin(BIN1_PORT, BIN1_PIN, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(BIN2_PORT, BIN2_PIN, GPIO_PIN_SET);
        PWM_SetRight(-speed);
    }
}