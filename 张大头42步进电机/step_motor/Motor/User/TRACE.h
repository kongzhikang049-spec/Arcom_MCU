#ifndef __TRACE_H
#define __TRACE_H

#include "PUBLIC.h"

// PID结构体声明
typedef struct
{
    float Kp;        // 比例系数
    float Ki;        // 积分系数
    float Kd;        // 微分系数
    float Pout;      // 比例输出
    float Iout;      // 积分输出
    float Dout;      // 微分输出

		uint8_t KpState;
    float Error;   // 当前偏差
    float LastErr; // 上一次偏差
    float Integral;// 积分累加
    float Out;     // 最终输出
} PID_TypeDef;

// 全局PID变量声明
extern PID_TypeDef TrackPID;

// 函数声明
float Track_Get_Error(void);
uint8_t Track_Get_White(void);
float PID_Track(PID_TypeDef *pid, float nowError);

#endif