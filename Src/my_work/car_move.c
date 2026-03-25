#include "tim.h"
#include "gpio.h"
#include "car_move.h"

void Car_Init(){
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_3);
    HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_4);
}

void Set_AllSpeed(uint16_t speed){
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_3, speed);
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_4, speed);
}

void Set_LeftSpeed(uint16_t speed){
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_3, speed);
}

void Set_RightSpeed(uint16_t speed){
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_4, speed);
}

uint16_t Get_LeftSpeed(){
    return __HAL_TIM_GET_COMPARE(&htim2, TIM_CHANNEL_3);
}

uint16_t Get_RightSpeed(){
    return __HAL_TIM_GET_COMPARE(&htim2, TIM_CHANNEL_4);
}

void Move_Front(){
    //控制左路正转
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, RESET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, SET);
    //控制右路正转
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, SET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, RESET);
}

void Move_Left(){
    //控制左路正转
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, RESET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, SET);
    //控制右路反转
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, RESET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, SET);
}

void Move_Right(){
    //控制左路反转
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, SET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, RESET);
    //控制右路正转
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, SET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, RESET);
}

void Move_Back(){
    //控制左路反转
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, SET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, RESET);
    //控制右路反转
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, RESET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, SET);
}

void Move_Stop(){
    //控制左路制动
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, RESET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, RESET);
    //控制右路制动
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, RESET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, RESET);
}

void Move_Left_Smooth(uint16_t speed){
    //设置左右轮差速
    Set_LeftSpeed(Get_LeftSpeed() - speed);
    Set_RightSpeed(Get_RightSpeed() + speed);
    //控制左路正转
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, RESET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, SET);
    //控制右路正转
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, SET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, RESET);
}

void Move_Right_Smooth(uint16_t speed){
    //设置左右轮差速
    Set_LeftSpeed(Get_LeftSpeed() + speed);
    Set_RightSpeed(Get_RightSpeed() - speed);
    //控制左路正转
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, RESET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, SET);
    //控制右路正转
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, SET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, RESET);
}


