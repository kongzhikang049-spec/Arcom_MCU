#include "DELAYUS.h"


//void Delay_us(uint32_t us)
//{
//    // SysTick时钟源是HCLK/8 = 168/8 = 21MHz
//    uint32_t ticks = us * (SystemCoreClock / 8 / 1000000);
//    uint32_t start = SysTick->VAL;
//    uint32_t cur;
//    do {
//        cur = SysTick->VAL;
//        if (cur <= start) {
//            start -= SysTick->LOAD;
//        }
//    } while (cur - start < ticks);
//}

//void Delay_us(uint32_t us) //利用CPU循环实现的非精准应用的微秒延时函数
//{
//    uint32_t delay = (HAL_RCC_GetHCLKFreq() / 8000000 * us);
//    while (delay--); //循环delay次，达到1微秒延时
//}

void Delay_us(uint32_t us)
{
    __HAL_TIM_SET_COUNTER(&htim6, 0);
    while (__HAL_TIM_GET_COUNTER(&htim6) < us);
}

