#include "PID.h"

PID_Typedef PID_L=
{
.Speed=0,
.position=0,
.Speed_err=0,
.Speed_last_err=0,
.Speed_Ki_Out=0,
.Speed_Ki_Out_max=200,
.Speed_PID_Out=0,
.Speed_Kp =0.93,
.Speed_Ki =0.23,
.Speed_Kd =0.0,  // 已补充
.R =33.5,
.setSpeed=-140,//负数往前
.setSpeed1=-140,
};


void LeftSpeed_Acc_Init(uint8_t acc)
{
	if(acc==1)
	{
			PID_L.Speed_Kp =0.33;
			PID_L.Speed_Ki =0.08;
			PID_L.Speed_Kd =0.0;  
			PID_L.Speed_Ki_Out_max=150;
	}
	if(acc==2)
	{
			PID_L.Speed_Kp =0.40;
			PID_L.Speed_Ki =0.11;
			PID_L.Speed_Kd =0.0;
			PID_L.Speed_Ki_Out_max=200;
	}
	if(acc==3)
	{
			PID_L.Speed_Kp =0.93;
			PID_L.Speed_Ki =0.23;
			PID_L.Speed_Kd =0.0;
			PID_L.Speed_Ki_Out_max=200;
	}
}

void PID_GetLeftSpeed(void)
{
	float tempSpeed=0;
	int16_t Encoder=0;
	
	Encoder = __HAL_TIM_GET_COUNTER(&htim4);
	 __HAL_TIM_SET_COUNTER(&htim4, 0);
	tempSpeed = ((float)Encoder/1457.0f)*(3.1415926f*2.0f)*PID_L.R/0.04f;
	PID_L.position+=Encoder;
	PID_L.Speed = tempSpeed;
//	OLED_ShowSignedNum (1,32,PID_L.Speed,4,OLED_8X16);
} 

void PID_LeftControl(void)
{
	PID_L.Speed_Target = PID_L.setSpeed;
	
	// 计算 当前误差
	PID_L.Speed_err =  PID_L.Speed-PID_L.Speed_Target  ;
	
	// 积分累加
	PID_L.Speed_Ki_Out += PID_L.Speed_Ki * PID_L.Speed_err;
	// 积分限幅（防止积分饱和，建议开启）
	if (PID_L.Speed_Ki_Out >PID_L.Speed_Ki_Out_max )  PID_L.Speed_Ki_Out = PID_L.Speed_Ki_Out_max;
	if (PID_L.Speed_Ki_Out < -PID_L.Speed_Ki_Out_max) PID_L.Speed_Ki_Out = -PID_L.Speed_Ki_Out_max;
	//OLED_ShowSignedNum(2,1,(int)PID_L.Speed_Ki_Out,5);
	// 完整 PID 公式：P + I + D
	PID_L.Speed_PID_Out = PID_L.Speed_Kp * PID_L.Speed_err
	                     + PID_L.Speed_Ki_Out
	                     + PID_L.Speed_Kd * (PID_L.Speed_err - PID_L.Speed_last_err);
	
	// 输出限幅
	if (PID_L.Speed_PID_Out > 400)  PID_L.Speed_PID_Out = 400;
	if (PID_L.Speed_PID_Out < -400) PID_L.Speed_PID_Out = -400;

	// 保存上一次误差（给微分用）
	PID_L.Speed_last_err = PID_L.Speed_err;

	Motor_SetLeft((int)PID_L.Speed_PID_Out);
}

void PID_LeftTask(void)
{
	PID_GetLeftSpeed();
	PID_LeftControl();
}


//右
PID_Typedef PID_R=
{
.Speed=0,
.position=0,
.Speed_err=0,
.Speed_last_err=0,
.Speed_Ki_Out=0,
.Speed_Ki_Out_max=200,
.Speed_PID_Out=0,
.Speed_Kp =0.93,
.Speed_Ki =0.23,
.Speed_Kd =0.0 ,  // 已补充
.R =33.5,
.setSpeed=140,//正数往前
.setSpeed1=140,

};


void RightSpeed_Acc_Init(uint8_t acc)
{
	if(acc==1)
	{
			PID_R.Speed_Kp =0.33;
			PID_R.Speed_Ki =0.08 ;
			PID_R.Speed_Kd =0.0; 
			PID_R.Speed_Ki_Out_max=150;
	}
	if(acc==2)
	{
			PID_R.Speed_Kp =0.40;
			PID_R.Speed_Ki =0.11;
			PID_R.Speed_Kd =0.0; 
			PID_R.Speed_Ki_Out_max=200;
		
	}
		if(acc==3)
	{
			PID_R.Speed_Kp =0.93;
			PID_R.Speed_Ki =0.23;
			PID_R.Speed_Kd =0.0; 
			PID_R.Speed_Ki_Out_max=200;
	}
}

void PID_GetRightSpeed(void)
{
	float tempSpeed=0;
	int16_t Encoder=0;
	
	Encoder = __HAL_TIM_GET_COUNTER(&htim2); 
   __HAL_TIM_SET_COUNTER(&htim2, 0);
	tempSpeed = ((float)Encoder/1457.0f)*(3.1415926f*2.0f)*PID_R.R/0.04f;
	PID_R.position+=Encoder;
	PID_R.Speed = tempSpeed;
//	OLED_ShowSignedNum (1,48,PID_R.Speed,4,OLED_8X16);
} 

void PID_RightControl(void)
{
	PID_R.Speed_Target = PID_R.setSpeed;
	
	// 计算当前误差
	PID_R.Speed_err = PID_R.Speed_Target - PID_R.Speed;
	
	// 积分累加
	PID_R.Speed_Ki_Out += PID_R.Speed_Ki * PID_R.Speed_err;
	
	// 积分限幅
	if (PID_R.Speed_Ki_Out > PID_R.Speed_Ki_Out_max)  PID_R.Speed_Ki_Out = PID_R.Speed_Ki_Out_max;
	if (PID_R.Speed_Ki_Out < -PID_R.Speed_Ki_Out_max) PID_R.Speed_Ki_Out = -PID_R.Speed_Ki_Out_max;
	//OLED_ShowSignedNum(4,1,(int)PID_L.Speed_Ki_Out,5);

	// 完整 PID 公式：P + I + D
	PID_R.Speed_PID_Out = PID_R.Speed_Kp * PID_R.Speed_err
	                     + PID_R.Speed_Ki_Out
	                     + PID_R.Speed_Kd * (PID_R.Speed_err - PID_R.Speed_last_err);
	
	// 输出限幅
	if (PID_R.Speed_PID_Out > 400)  PID_R.Speed_PID_Out = 400;
	if (PID_R.Speed_PID_Out < -400) PID_R.Speed_PID_Out = -400;
	  
	// 保存上一次误差
	PID_R.Speed_last_err = PID_R.Speed_err;

	Motor_SetRight((int)PID_R.Speed_PID_Out);
}
 
void PID_RightTask(void)
{
	PID_GetRightSpeed();
	PID_RightControl();
}



// 全局静态变量，用于保存 PID 内部状态（必须加）
static float angle_last_error = 0;
static float angle_integral = 0;

// ===================== 角度PID 闭环转向函数（完整版） =====================
// 作用：根据目标角度，输出左右轮矫正速度
void Turn_To_Angle(float target_angle, int16_t base_L, int16_t base_R)
{
    // 1. 获取当前角度
    float current_angle = HWT101.yaw_angle;

    // 2. 计算角度误差
    float error = target_angle - current_angle;

    // 3. PID 参数（转向力度）
    float Kp = 0.15f;
    float Ki = 0.25f;
    float Kd = 0.0f;

    // 4. 积分累加（防积分饱和）
    angle_integral += error;
    if(angle_integral > 150)  angle_integral = 150;
    if(angle_integral < -150) angle_integral = -150;

    // 5. 微分项
    float deriv = error - angle_last_error;

    // 6. 完整 PID 输出
    float adjust = (
        Kp * error +
        Ki * angle_integral +
        Kd * deriv
    );

    // 7. 矫正限幅（防止转向太猛） 
    if(adjust > 80.0f)  adjust = 80.0f;
    if(adjust < -80.0f) adjust = -80.0f;
  
    // 8. 输出给左右轮速度PID  
    int pwm_l = (int)(base_L - adjust*0.8);
    int pwm_r = (int)(base_R +adjust*0.75);
    Motor_SetLeft(pwm_l);
		Motor_SetRight(pwm_r);
    // 9. 保存上一次误差
    angle_last_error = error;
}

static float angle_last_error1 = 0;
static float angle_integral1 = 0;

// ===================== 角度PID 闭环转向函数（完整版） =====================
// 作用：根据目标角度，输出左右轮矫正速度
void Turn_To_Angle1(float target_angle, float base_L, float base_R)
{
    // 1. 获取当前角度
    float current_angle = HWT101.yaw_angle;

    // 2. 计算角度误差
    float error = target_angle - current_angle;

    // 3. PID 参数（转向力度）
    float Kp = 2.0f;//0.3
    float Ki = 0.0002f;//0.2
    float Kd = 0.0f;

    // 4. 积分累加（防积分饱和）
    angle_integral1 += error;
    if(angle_integral1 > 12)  angle_integral1 = 12;
    if(angle_integral1 < -12) angle_integral1 = -12;

    // 5. 微分项
    float deriv = error - angle_last_error1;

    // 6. 完整 PID 输出
    float adjust = (
        Kp * error +
        Ki * angle_integral1 +
        Kd * deriv
    );

    // 7. 矫正限幅（防止转向太猛） 
    if(adjust > 150.0f)  adjust = 150.0f;
    if(adjust < -150.0f) adjust = -150.0f;
  
    // 8. 输出给左右轮速度PID  
		PID_L.setSpeed  = base_L + adjust;
    PID_R.setSpeed = base_R + adjust;//- adjust
//    Motor_SetLeft(pwm_l);
//		Motor_SetRight(pwm_r);
    // 9. 保存上一次误差
    angle_last_error1 = error;
}
