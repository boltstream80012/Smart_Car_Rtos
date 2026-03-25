#include "motor_contol.h"
#include "car_move.h"
#include "my_usart.h"
#include "main.h"
#include "task.h"
#include "main.h"
#include "queue.h"
#include "timers.h"

TimerHandle_t FrontTimerHandle = NULL;
void BackFront_TimerCallback(TimerHandle_t xTimer);

void Motor_Control_Task(){
    Car_Init();
    while (1)
    {   
        ulTaskNotifyTake(pdTRUE, osWaitForever);
        if (FrontTimerHandle != NULL) // 如果定时器存在，说明之前已经启动过了，先删除它
        {
            xTimerDelete(FrontTimerHandle, 0);
            FrontTimerHandle = NULL;
        }
        osDelay(1);
        Set_AllSpeed(Get_Speed());
        switch (Get_State())
        {
        case FRONT:
            Move_Front();
            break;
        case LEFT:
            Move_Left();
            break;
        case RIGHT:
            Move_Right();
            break;
        case BACK:
            Move_Back();   
            break;
        case STOP:
            Move_Stop();
            break;
        }
        xTaskNotify(BuzzerTaskHandle, 0, eSetValueWithOverwrite); //通知蜂鸣器任务开启
        FrontTimerHandle = xTimerCreate("FrontTimer", pdMS_TO_TICKS(2500), pdFALSE, NULL, BackFront_TimerCallback); //创建一个单次定时器，定时3秒
        xTimerStart(FrontTimerHandle, 0); // 启动定时器
    }

}

void BackFront_TimerCallback(TimerHandle_t xTimer){
    if(Get_State() != STOP && Get_State() != BACK){ // 如果当前状态不是停止或后退，就切换到前进状态
        Set_State(FRONT);
        Move_Front();
    }
    xTaskNotify(BuzzerTaskHandle, 1, eSetValueWithOverwrite); //通知蜂鸣器任务关闭
}


