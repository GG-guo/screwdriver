/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32f1xx_hal.h"

#include "FreeRTOS.h"
#include "task.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/

/* USER CODE BEGIN Private defines */
extern osMessageQId Key_QueueHandle;
extern osMessageQId Led_QueueHandle;

extern osThreadId Motor_TaskHandle;
extern osThreadId keyScan_TaskHandle;
extern osThreadId Adc_TaskHandle;
extern osThreadId Menu_TaskHandle;
extern osThreadId LowPower_TaskHandle;
extern osThreadId Led_TaskHandle;
extern osThreadId LowPower_TaskHandle;

extern osMutexId Servo_MutexHandle;

/* 低功耗(Stop)：空闲活动时间戳与超时 */
extern volatile uint32_t g_last_active_tick;
#define IDLE_TIMEOUT_MS   (30000U)            /* 空闲30s后进入Stop模式 */
#define FEED_ACTIVE()     do{ g_last_active_tick = osKernelSysTick(); }while(0)

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
