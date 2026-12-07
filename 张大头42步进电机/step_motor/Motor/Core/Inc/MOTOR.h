#ifndef __MOTOR_H
#define __MOTOR_H
#include "PUBLIC.h"

extern UART_HandleTypeDef huart2;
void X_Motor_DriveEnable(uint8_t addr, uint8_t state,  uint8_t sync);
void X_Motor_SpeedControl(uint8_t addr, int16_t speed, uint8_t accel, uint8_t sync);
int16_t X_speed(uint16_t x_coordinate);

void Y_Motor_DriveEnable(uint8_t addr, uint8_t state,  uint8_t sync);
void Y_Motor_SpeedControl(uint8_t addr, int16_t speed, uint8_t accel, uint8_t sync);
int16_t Y_speed(uint16_t y_coordinate);

#endif
