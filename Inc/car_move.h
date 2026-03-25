#ifndef __CAR_MOVE_H__
#define __CAR_MOVE_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

void Car_Init(void);

void Set_AllSpeed(uint16_t speed);
void Set_LeftSpeed(uint16_t speed);
void Set_RightSpeed(uint16_t speed);

uint16_t Get_LeftSpeed(void);
uint16_t Get_RightSpeed(void);

void Move_Front(void);
void Move_Left(void);
void Move_Right(void);
void Move_Back(void);
void Move_Stop(void);

void Move_Left_Smooth(uint16_t speed);
void Move_Right_Smooth(uint16_t speed);

#ifdef __cplusplus
}
#endif

#endif