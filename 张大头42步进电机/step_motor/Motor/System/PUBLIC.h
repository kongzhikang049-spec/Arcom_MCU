#ifndef __PUBLIC_H
#define __PUBLIC_H

#include <stdio.h>      
#include <stdarg.h>    
#include <string.h>    
#include <stdint.h>    
#include <stdlib.h>     
#include <math.h>       
#include <stdbool.h>  

#include "main.h"            
#include "tim.h"
#include "usart.h"
#include "gpio.h"

#include "OLED.h"
#include "OLED_Data.h"
#include "DELAYUS.h"
#include "KEY.h"
#include "MOTOR.h"


#define UART_BUF_LEN 4

extern uint8_t uart_rx_data;
extern uint8_t uart_buf[UART_BUF_LEN];
extern uint8_t uart_rx_i;
extern uint8_t target_x;
extern uint8_t Xdir;
extern int16_t XSPEED;


#endif


