#include "my_oled.h"
#include "driver_oled.h"
#include "my_usart.h"

static void Oled_State(void);

void Oled_Task(void *argument){
    (void)argument;
    OLED_Init();
    OLED_Clear();
    while (1)
    {   
        Oled_State();
        OLED_PrintString(3, 1, "speed:");
        OLED_PrintSignedVal(6, 1, Get_Speed());
        osDelay(500);
    }
    
}

static void Oled_State(void){
    switch (Get_State())
    {
    case FRONT:
        OLED_PrintString(0, 0, "state:FRONT");
        break;
    case LEFT:
        OLED_PrintString(0, 0, "state:LEFT");
        break;
    case RIGHT:
        OLED_PrintString(0, 0, "state:RIGHT");
        break;
    case BACK:
        OLED_PrintString(0, 0, "state:BACK");
        break;
    case STOP:
        OLED_PrintString(0, 0, "state:STOP");
        break;
    default:
        break;
    }
}