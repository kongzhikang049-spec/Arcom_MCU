#include "HWT101.h"

HWT101_TypeDef HWT101={0};
uint8_t rx_state=0;
uint8_t rx_index=0;
uint8_t rx_buffer[11]={0};



// 输入字节处理（在串口中断中调用）
void HWT101_InputByte(uint8_t data)
{
				if(rx_index == 0)
				{
					if(data != 0x55)
					{
						return;
					}
					rx_buffer[rx_index++] = data;
				}
				else
				{

							rx_buffer[rx_index++] = data;
							if (rx_index >= 11)
							{
								  ParseHWT101Data(rx_buffer, 11);
									rx_index = 0;

							}
				}
}
				
void ParseHWT101Data(uint8_t *data, uint16_t length)
{

    if (data[0] == 0x55 && data[1] == 0x53)
    {

        int16_t raw = (int16_t)((data[7] << 8) | data[6]);
        float angle = ((float)raw / 32768.0f) * 180.0f;
        
        if (angle > 360.0f) angle -= 360.0f;
        if (angle < 0.0f) angle += 360.0f;
        HWT101.yaw_angle = angle;
    }
    else if (data[0] == 0x55 && data[1] == 0x52)
    {

        int16_t raw = (int16_t)((data[7] << 8) | data[6]);
        float omega = ((float)raw / 32768.0f) * 2000.0f;
        
        HWT101.wz = omega;
    }
}

