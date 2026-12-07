#ifndef __PID_H
#define __PID_H

#include "PUBLIC.h"

typedef struct
{
	float Speed;
	int16_t position;
	float R;
	
	float setSpeed;
	float setSpeed1;
	
	float Speed_Kp; 
	float Speed_Ki;
	float Speed_Kd;    // 已补充
	
	float Speed_Target;
	float Speed_err;	  // 当前误差
	float Speed_last_err; // 上一次误差（微分专用）
	float Speed_Ki_Out;   // 积分输出
	float Speed_Ki_Out_max;
	float Speed_PID_Out;  // 总输出
	
}PID_Typedef;

void LeftSpeed_Acc_Init(uint8_t acc);
void RightSpeed_Acc_Init(uint8_t acc);

void PID_GetLeftSpeed(void);
void PID_GetRightSpeed(void);

void PID_LeftTask(void);
void PID_RightTask(void);

extern PID_Typedef PID_L;
extern PID_Typedef PID_R;

void Turn_To_Angle(float target_angle, int16_t base_L, int16_t base_R);
void Turn_To_Angle1(float target_angle, float base_L, float base_R);

#endif
