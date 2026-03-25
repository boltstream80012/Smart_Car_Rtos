#ifndef __MY_USART_H
#define __MY_USART_H
#include "main.h"

void My_Usart_Start();
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart);
void Uart_Task();
void Uart_Handle();
uint8_t Get_State();
uint16_t Get_Speed();
void Set_State(uint8_t state);
#endif