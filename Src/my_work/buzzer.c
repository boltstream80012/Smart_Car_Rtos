#include "buzzer.h"
#include "task.h"

void Buzzer_Task(void *argument){
    (void)argument;
    uint32_t data;
    while (1)
    {
        xTaskNotifyWait(0, 0, &data, osWaitForever); //等待通知
        if(data == 0){ //如果通知值为0，说明要响蜂鸣器
            while (!data) 
            {
                Buzzer_On();
                osDelay(400);
                Buzzer_Off();
                osDelay(400);
                xTaskNotifyWait(0, 0, &data, 0); //检查是否有新的通知，如果有就更新data的值
            }
            Buzzer_Off(); //关闭蜂鸣器
        }
    }
}

void Buzzer_On(void)
{
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_SET);
}

void Buzzer_Off(void)
{
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, GPIO_PIN_RESET);
}
