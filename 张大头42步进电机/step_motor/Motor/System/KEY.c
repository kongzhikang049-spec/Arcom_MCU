#include "KEY.h"



//// 按键扫描 按下返回1
//uint8_t Key_Scan(uint8_t key_id)
//{
//    uint8_t state = 1;

//    // 读取按键
//    switch(key_id)
//    {
//        case 1: state = HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_1);  break;
//        case 2: state = HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_7);  break;
//        default: return 0;
//    }

//    // 消抖 + 按下触发
//    if(state == 0)
//    {
//        HAL_Delay(20); // 消抖
//        if(state == 0)
//        {
//            while(state == 0) // 等待松开
//            {
//                switch(key_id)
//                {
//                    case 1: state = HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_1); break;
//                    case 2: state = HAL_GPIO_ReadPin(GPIOD, GPIO_PIN_7); break;
//                }
//            }
//            return 1;
//        }
//    }
//    return 0;
//}

//// 扫描所有按键，返回 1/2/3，无返回0
//uint8_t Key_ScanAll(void)
//{
//    if(Key_Scan(1)) return 1;
//    if(Key_Scan(2)) return 2;
//    return 0;
//}

//// 按键处理函数 - 专门处理按键按下后的逻辑
//void Key_Process(void)
//{
//    uint8_t key = Key_ScanAll();
//    
//	
//    switch(key)
//    {
//        case 1: // PD1按键被按下
//            SetCir++; // setcir加1
//            // 可以在这里添加其他PD1按键的功能
//				    teacher_loop=SetCir;
//            break;
//            
//        case 2: // PD7按键被按下
//						LetGo=1;
//						break;
//    }
//}
