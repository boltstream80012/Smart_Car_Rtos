/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "my_usart.h"
#include "infrared_track.h"
#include "motor_contol.h"
#include "my_oled.h"
#include "buzzer.h"
#include "queue.h"
#include "semphr.h"
#include "i2c.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
//QueueHandle_t UartQueue; // ����һ�����о��????
TaskHandle_t UartTask;

osThreadId_t UartTaskHandle;
const osThreadAttr_t UartTask_attributes = {
  .name = "UartTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal3,
};

osThreadId_t MotorControlTaskHandle;
const osThreadAttr_t Motor_ControlTask_attributes = {
  .name = "MotorControlTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal5,
};

osThreadId_t OledTaskHandle;
const osThreadAttr_t OledTask_attributes = {
  .name = "OledTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow2,
};

osThreadId_t BuzzerTaskHandle;
const osThreadAttr_t BuzzerTask_attributes = {
  .name = "BuzzerTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityLow,
};

osMessageQueueId_t UartRxQueueHandle;

osMessageQueueAttr_t UartRxQueue_attributes = {
  .name = "UartRxQueue"
};

/* USER CODE END Variables */
/* Definitions for StartTask */
osThreadId_t StartTaskHandle;
const osThreadAttr_t StartTask_attributes = {
  .name = "StartTask",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for CanUseUart */
osSemaphoreId_t CanUseUartHandle;
const osSemaphoreAttr_t CanUseUart_attributes = {
  .name = "CanUseUart"
};


/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void Start_Task(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* Create the semaphores(s) */
  /* creation of CanUseUart */
  CanUseUartHandle = osSemaphoreNew(1, 0, &CanUseUart_attributes);

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of StartTask */
  StartTaskHandle = osThreadNew(Start_Task, NULL, &StartTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_Start_Task */
/**
  * @brief  Function implementing the StartTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_Start_Task */
void Start_Task(void *argument)
{
  /* USER CODE BEGIN Start_Task */
  /* Infinite loop */
  // while (1)
  // {
  //   HAL_I2C_Master_Transmit(&hi2c2, 0x3C << 1, (uint8_t*)"Hello", 5, 100);
  //   osDelay(100);
  // }
  
    UartRxQueueHandle = osMessageQueueNew(100, sizeof(uint8_t), &UartRxQueue_attributes);

    UartTaskHandle = osThreadNew(Uart_Task, NULL, &UartTask_attributes);
    //OledTaskHandle = osThreadNew(Oled_Task, NULL, &OledTask_attributes);
    MotorControlTaskHandle = osThreadNew(Motor_Control_Task, NULL, &Motor_ControlTask_attributes);
    BuzzerTaskHandle = osThreadNew(Buzzer_Task, NULL, &BuzzerTask_attributes);
    
    vTaskDelete(NULL);
  /* USER CODE END Start_Task */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

