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

#include "Thread_key.h"
#include "Thread_menu.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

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

/* USER CODE END Variables */
osThreadId Motor_TaskHandle;
osThreadId keyScan_TaskHandle;
osThreadId Adc_TaskHandle;
osThreadId Menu_TaskHandle;
osThreadId LowPower_TaskHandle;
osThreadId Led_TaskHandle;

osMessageQId Key_QueueHandle;
osMessageQId Led_QueueHandle;

osMutexId Servo_MutexHandle;

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

//void MotorTaskFunc(void const * argument);
//void KeyTaskFunc(void const * argument);
void BatTaskFunc(void const * argument);
//void MenuTaskFunc(void const * argument);
void LowPowerTaskFunc(void const * argument);
void LedTaskFunc(void const * argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/* GetIdleTaskMemory prototype (linked to static allocation support) */
void vApplicationGetIdleTaskMemory( StaticTask_t **ppxIdleTaskTCBBuffer, StackType_t **ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize );

/* USER CODE BEGIN GET_IDLE_TASK_MEMORY */
static StaticTask_t xIdleTaskTCBBuffer;
static StackType_t xIdleStack[configMINIMAL_STACK_SIZE];

void vApplicationGetIdleTaskMemory( StaticTask_t **ppxIdleTaskTCBBuffer, StackType_t **ppxIdleTaskStackBuffer, uint32_t *pulIdleTaskStackSize )
{
  *ppxIdleTaskTCBBuffer = &xIdleTaskTCBBuffer;
  *ppxIdleTaskStackBuffer = &xIdleStack[0];
  *pulIdleTaskStackSize = configMINIMAL_STACK_SIZE;
  /* place for user code */
}
/* USER CODE END GET_IDLE_TASK_MEMORY */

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

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  osMutexDef(Servo_Mutex);
  Servo_MutexHandle = osMutexCreate(osMutex(Servo_Mutex));
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* Create the queue(s) */
  /* definition and creation of Key_Queue */
  osMessageQDef(Key_Queue, 8, uint16_t);
  Key_QueueHandle = osMessageCreate(osMessageQ(Key_Queue), NULL);

  /* definition and creation of Led_Queue */
  osMessageQDef(Led_Queue, 4, _GEAR);
  Led_QueueHandle = osMessageCreate(osMessageQ(Led_Queue), NULL);

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* definition and creation of Motor_Task */
  osThreadDef(Motor_Task, MotorTaskFunc, osPriorityAboveNormal, 0, 512);
  Motor_TaskHandle = osThreadCreate(osThread(Motor_Task), NULL);

  /* definition and creation of keyScan_Task */
  osThreadDef(keyScan_Task, KeyTaskFunc, osPriorityHigh, 0, 256);
  keyScan_TaskHandle = osThreadCreate(osThread(keyScan_Task), NULL);

  /* definition and creation of Adc_Task */
  osThreadDef(Adc_Task, BatTaskFunc, osPriorityNormal, 0, 256);
  Adc_TaskHandle = osThreadCreate(osThread(Adc_Task), NULL);

  /* definition and creation of Menu_Task */
  osThreadDef(Menu_Task, MenuTaskFunc, osPriorityNormal, 0, 512);
  Menu_TaskHandle = osThreadCreate(osThread(Menu_Task), NULL);

  /* definition and creation of LowPower_Task */
  osThreadDef(LowPower_Task, LowPowerTaskFunc, osPriorityLow, 0, 256);
  LowPower_TaskHandle = osThreadCreate(osThread(LowPower_Task), NULL);

  /* definition and creation of Led_Task */
  osThreadDef(Led_Task, LedTaskFunc, osPriorityLow, 0, 128);
  Led_TaskHandle = osThreadCreate(osThread(Led_Task), NULL);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

}



/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */

