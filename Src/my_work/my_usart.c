#include "main.h"
#include "task.h" 
#include "my_usart.h"
#include "usart.h"
#include <string.h>
#include <stdlib.h>
#include "car_move.h"
#include <stdio.h>

static uint8_t stateshow = FRONT;
static uint16_t speedshow = 20;
static uint8_t data;
uint8_t buffer[Uart_ReceiveLength];



void My_Usart_Start(){
    HAL_UART_Receive_IT(&huart1, &data, 1);
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart){
    BaseType_t pxHigherPriorityTaskWoken = pdFALSE;
    static uint8_t state = 0;
    //printf("Receive: %c\r\n", data);
    if(huart == &huart1){
        if (state == 0)
        {         
            if(data == '@'){
                state = 1;
            }
        }else if(state == 1){
            if(data == '\r'){
                state = 2;
            }else{
                if(osMessageQueuePut(UartRxQueueHandle, &data, 0, 0) == osErrorNoMemory){
                    vTaskNotifyGiveFromISR(UartTaskHandle, &pxHigherPriorityTaskWoken);
                    state = 0;
                }
            }
        }else if (state == 2)
        {
            if(data == '\n'){
                state = 0;
                vTaskNotifyGiveFromISR(UartTaskHandle, &pxHigherPriorityTaskWoken);
            }else{
                state = 1;
            }
        }
        
        HAL_UART_Receive_IT(&huart1, &data, 1);
        portYIELD_FROM_ISR(pxHigherPriorityTaskWoken);
    }
}

void Uart_Task(){
    My_Usart_Start();
    printf("Uart Task Start\r\n");
    while (1)
    {   
        ulTaskNotifyTake(pdTRUE, osWaitForever);
        printf("Receive\r\n");
        uint16_t len = 0;   
        memset(buffer, 0, sizeof(buffer));
        while (len < Uart_ReceiveLength - 1)
        {
            osStatus_t queuestate = osMessageQueueGet(UartRxQueueHandle, &buffer[len], NULL, 0);
            if(queuestate == osOK){
                len++;
                continue;
            }else if (queuestate == osErrorResource)
            {
                break;
            }
            break;
        }
        buffer[len] = '\0';   
        printf("Received: %s\r\n", buffer);
        Uart_Handle();
        osDelay(2);
    }
    

}   

void Uart_Handle(){

    static uint8_t isspeed = 0;
        if(isspeed){
            if(!strstr((const char *)buffer, "NOTSPEED")){
                uint16_t speed = strtol((const char *)buffer, NULL, 10);
                Set_AllSpeed(speed);
                speedshow = speed;
            }  
            isspeed = 0;
        }

        if(strstr((const char *)buffer, "FRONT")){
            stateshow = FRONT;
        }else if(strstr((const char *)buffer, "LEFT")){
            stateshow = LEFT;
        }else if(strstr((const char *)buffer, "RIGHT")){
            stateshow = RIGHT;
        }else if(strstr((const char *)buffer, "BACK")){
            stateshow = BACK;
        }else if(strstr((const char *)buffer, "STOP")){
            stateshow = STOP;
        }else if(strstr((const char *)buffer, "SPEED")){
            isspeed = 1;
        }
        xTaskNotifyGive(MotorControlTaskHandle);
}

uint8_t Get_State(){
    return stateshow;
}

void Set_State(uint8_t state){
    stateshow = state;
}

uint16_t Get_Speed(){
    return speedshow;
}


