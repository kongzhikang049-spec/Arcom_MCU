#include "TRACE.h"

#define BLACK_LEVEL    0   // 黑线=0，白线=1（你原来的定义）

// 8路循迹引脚（完全沿用你的）
#define TRACK1_PIN     GPIO_PIN_7
#define TRACK1_PORT    GPIOE
#define TRACK2_PIN     GPIO_PIN_8
#define TRACK2_PORT    GPIOE
#define TRACK3_PIN     GPIO_PIN_9
#define TRACK3_PORT    GPIOE
#define TRACK4_PIN     GPIO_PIN_10
#define TRACK4_PORT    GPIOE
#define TRACK5_PIN     GPIO_PIN_11
#define TRACK5_PORT    GPIOE
#define TRACK6_PIN     GPIO_PIN_12
#define TRACK6_PORT    GPIOE
#define TRACK7_PIN     GPIO_PIN_13
#define TRACK7_PORT    GPIOE
#define TRACK8_PIN     GPIO_PIN_14
#define TRACK8_PORT    GPIOE

// ===================== PID 实例（全局）=====================
PID_TypeDef TrackPID = {
    .Kp = 3.0f,     // 比例（温柔矫正）3
    .Ki = 0.000f,    // 积分（很小，防跑偏）0.01
    .Kd = 0.00f,     // 微分（防抖、柔化）0.02 
    .Pout = 0,
    .Iout = 0,
    .Dout = 0,
    .KpState=0,
    .Error = 0,
    .LastErr = 0,
    .Integral = 0,
    .Out = 0
};

// ===================== 8路加权循迹偏差计算（平滑核心）=====================
float Trace_err = 0;
float Track_Get_Error(void)
{
    uint8_t s[8];
    float sum = 0;
    float cnt = 0;

    // 读取8路（左→右：1~8）—— 已修复引脚错误！
    s[0] = HAL_GPIO_ReadPin(TRACK1_PORT, TRACK1_PIN);
    s[1] = HAL_GPIO_ReadPin(TRACK2_PORT, TRACK2_PIN);
    s[2] = HAL_GPIO_ReadPin(TRACK3_PORT, TRACK3_PIN);
    s[3] = HAL_GPIO_ReadPin(TRACK4_PORT, TRACK4_PIN);
    s[4] = HAL_GPIO_ReadPin(TRACK5_PORT, TRACK5_PIN);
    s[5] = HAL_GPIO_ReadPin(TRACK6_PORT, TRACK6_PIN);
    s[6] = HAL_GPIO_ReadPin(TRACK7_PORT, TRACK7_PIN);
    s[7] = HAL_GPIO_ReadPin(TRACK8_PORT, TRACK8_PIN);

    // 8路权重：左负 → 中间0 → 右正（精准偏移）
   float Trace_weight[8] ={9.5 ,9.5 ,9.5 ,9.5 ,
													9.5 ,9.3  ,8.4 ,8.9 };//{9.0 ,9.5 ,8.5 ,7 ,0 ,8.5 ,9.5 ,9.0 }
											

    // 加权计算
    for(int i=0; i<8; i++)
    {
        if(s[i] == BLACK_LEVEL) // 检测到黑线
        {
//						if(i>=4)
//						{
//								Trace_weight[4]=7;
//						}
//						else
//						{
//								Trace_weight[4]=0;						
//						}
            sum += Trace_weight[i];
            cnt++;
        }
    }
    // 丢线保持上次偏差
    if(cnt == 0) return Trace_err;

    Trace_err = sum/cnt;  // 除以cnt，能够达到平滑，这个很重要
    return Trace_err;
}

//全部没有黑线返回1
uint8_t Track_Get_White(void)
{
    uint8_t s[8];
    // 读取8路（左→右：1~8）—— 已修复引脚错误！
    s[0] = HAL_GPIO_ReadPin(TRACK1_PORT, TRACK1_PIN);
    s[1] = HAL_GPIO_ReadPin(TRACK2_PORT, TRACK2_PIN);
    s[2] = HAL_GPIO_ReadPin(TRACK3_PORT, TRACK3_PIN);
    s[3] = HAL_GPIO_ReadPin(TRACK4_PORT, TRACK4_PIN);
    s[4] = HAL_GPIO_ReadPin(TRACK5_PORT, TRACK5_PIN);
    s[5] = HAL_GPIO_ReadPin(TRACK6_PORT, TRACK6_PIN);
    s[6] = HAL_GPIO_ReadPin(TRACK7_PORT, TRACK7_PIN);
    s[7] = HAL_GPIO_ReadPin(TRACK8_PORT, TRACK8_PIN);

    // 判断：只要任意一路有黑线，就返回 0
    if(s[0]==0 || s[1]==0 || s[2]==0 || s[3]==0 ||
       s[4]==0 || s[5]==0 || s[6]==0 || s[7]==0)
    {
        return 0;
    }
    // 全部都没有黑线，返回 1
    else
    {
        return 1;
    }
}

// ===================== 位置式PID（完美柔化矫正）=====================
float PID_Track(PID_TypeDef *pid, float nowError)
{
    pid->Error = nowError;

    // 比例
    pid->Pout = pid->Kp * pid->Error;


    // 积分 + 限幅（防飘）
    pid->Integral += pid->Error;
    pid->Iout = pid->Ki * pid->Integral;
//	  if(pid->Iout >  6  )  pid->Iout =  6;
//    if(pid->Iout < -6 )  pid->Iout = -6 ;

    // 微分（柔化、不抖）
    pid->Dout = pid->Kd * (pid->Error - pid->LastErr);

    // 总输出
    pid->Out = pid->Pout + pid->Iout + pid->Dout;

    // 输出限幅（温柔调整）
//    if(pid->Out >  35) pid->Out =  35;
//    if(pid->Out < -35) pid->Out = -35;

    // 保存上一次误差
    pid->LastErr = pid->Error;
 
    // OLED显示PID输出（你原来的）
//		OLED_ShowFloatNum(1,16, pid->Out,4,3 ,OLED_8X16);

    return pid->Out;
}