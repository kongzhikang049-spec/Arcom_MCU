#include "PUBLIC.h"             

#define UART_BUF_LEN 4
uint8_t uart_rx_data;
uint8_t uart_buf[UART_BUF_LEN];
uint8_t uart_rx_i = 0;

// 解析后的数据
uint8_t target_x = 160;
uint8_t Xdir=0x01;;
int16_t XSPEED=0;
