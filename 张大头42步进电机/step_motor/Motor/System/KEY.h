#ifndef __KEY_H
#define __KEY_H
#include "PUBLIC.h"


// 按键扫描 按下返回1
uint8_t Key_Scan(uint8_t key_id);

// 扫描所有按键，返回 1/2/3，无返回0
uint8_t Key_ScanAll(void);

void Key_Process(void);


#endif