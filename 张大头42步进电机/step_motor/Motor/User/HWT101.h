#ifndef __HWT101_H
#define __HWT101_H

#include "PUBLIC.h"

typedef struct {
  float wz;
  float yaw_angle;
	float correct;
} HWT101_TypeDef;

extern HWT101_TypeDef HWT101;

extern uint8_t rx_state;
extern uint8_t rx_index;
extern uint8_t rx_buffer[11];


void HWT101_InputByte(uint8_t data);  // 新增：输入字节处理函数
void ParseHWT101Data(uint8_t *data, uint16_t length);

#endif
