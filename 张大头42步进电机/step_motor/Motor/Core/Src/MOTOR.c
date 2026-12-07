#include "MOTOR.h"


//X 方向数据处理
void X_Motor_DriveEnable(uint8_t addr, uint8_t state, uint8_t sync)
{
    uint8_t cmd[6];
    cmd[0] = addr;          // 地址
    cmd[1] = 0xF3;          // 功能码
		cmd[2] = 0xAB;           // 不知什么
    cmd[3] = state; 					 // 使能状态
    cmd[4] = sync;          // 多机同步标志
    cmd[5] = 0x6B;          // 校验 
 
	
		HAL_UART_Transmit(&huart3, cmd, sizeof(cmd), 10);

} 
int16_t err=0,errplus=0,lasterr=0;
float kp=0,ki=0,kd=0;
int16_t putspeed=0;
int16_t X_speed(uint16_t x_coordinate)
{
	//OLED_ShowNum(3,1,1,3);
  kp=0.16,ki=0.01,kd=0.01;
	//x_coordinate目标速度 由视觉发送
	err = x_coordinate-160;
	
  if(err>=0)
	{
		Xdir=0x00;
		//HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_SET);
		//OLED_ShowNum(1,1,1,3);

	}	
	if(err<0)
	{
		Xdir=0x01;
		//HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_RESET);

	}

	errplus+=err;
	putspeed = (int)(kp*err+ki*errplus+kd*(err-lasterr));
	lasterr=err;
	//OLED_ShowNum(3, 1, putspeed, 3);
//		i=i+1;
//		if(i<5)
//		{
//			OLED_ShowNum(3, 1, i, 3);
//		}
	return putspeed;

}

void X_Motor_SpeedControl(uint8_t addr,int16_t speed, uint8_t accel, uint8_t sync)
{
		uint8_t speed_h = (abs(speed)) >> 8 & 0xFF;  // 高8位
		uint8_t speed_l = (abs(speed)) & 0xFF;         // 低8位
    uint8_t cmd[8];
    cmd[0] = addr;          // 地址
    cmd[1] = 0xF6;          // 功能码
    cmd[2] = Xdir;           // 方向	
    cmd[3] =speed_h ;         // 速度高8位
		cmd[4] =speed_l;		      //速度低8位
    cmd[5] = accel;         // 加速度
    cmd[6] = sync;          // 多机同步标志
    cmd[7] = 0x6B;          // 校验
 
	// 阻塞式发送（也可改用中断/ DMA方式）
		//HAL_Delay_us(1);//连续发送间隔一定时间
	  //OLED_ShowNum(3, 1, 3, 3);

		HAL_UART_Transmit(&huart2, cmd, sizeof(cmd), 10);
//		i+=1;
//		if(i>=5)
//		{
//			OLED_ShowNum(3, 1, i, 3);
//		}
} 




