/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    gpio.h
  * @brief   This file contains all the function prototypes for
  *          the gpio.c file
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
#ifndef __GPIO_H__
#define __GPIO_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

#define KEY_1_VALID								(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_8)? 0:1)
#define KEY_2_VALID								(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_5)? 0:1)
#define KEY_3_VALID								(HAL_GPIO_ReadPin(GPIOA, GPIO_PIN_6)? 0:1)

#define LED1_ON									HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_RESET)
#define LED1_OFF								HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0, GPIO_PIN_SET)
#define LED2_ON									HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_RESET)
#define LED2_OFF								HAL_GPIO_WritePin(GPIOA, GPIO_PIN_1, GPIO_PIN_SET)
#define LED3_ON									HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_RESET)
#define LED3_OFF								HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_SET)

#define SOLENOID_ON							HAL_GPIO_WritePin(GPIOA, GPIO_PIN_15, GPIO_PIN_SET)
#define SOLENOID_OFF						HAL_GPIO_WritePin(GPIOA, GPIO_PIN_15, GPIO_PIN_RESET)


#define SERVO_ON							HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9, GPIO_PIN_SET)
#define SERVO_OFF						HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9, GPIO_PIN_RESET)

#define BUZ_ON							HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET)
#define BUZ_OFF						HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET)

#define LED3_TOGGLE()    do{ HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_2); }while(0)       /* LED3 = !LED3 */
#define LED2_TOGGLE()    do{ HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_1); }while(0)       /* LED2 = !LED2 */
#define LED1_TOGGLE()    do{ HAL_GPIO_TogglePin(GPIOA, GPIO_PIN_0); }while(0)       /* LED1 = !LED1 */

/* USER CODE END Includes */
  
/* USER CODE BEGIN Private defines */

/* PC13 无源蜂鸣器默认驱动频率 (Hz) */
#define BUZ_DEFAULT_FREQ        4000U

/* USER CODE END Private defines */

void MX_GPIO_Init(void);

/* USER CODE BEGIN Prototypes */

/* ============================================================================
 *  PC13 无源蜂鸣器 —— 软件 PWM (TIM3 中断翻转引脚)
 *  说明: PC13 属于备份域引脚, 无定时器复用功能, 无法用硬件 PWM, 故采用
 *        定时器中断翻转 GPIO 的软件 PWM 方案, 输出 50% 占空比方波。
 * ==========================================================================*/
void Buzzer_PWM_Init(void);                     /* 初始化 TIM3 (调用一次, 不发声) */
void Buzzer_PWM_Deinit(void);                   /* 反初始化: 停声并释放 TIM3 资源 */
void Buzzer_On(uint32_t freq_hz);               /* 以指定频率持续发声 */
void Buzzer_Off(void);                          /* 停止发声 */
//void Buzzer_Beep(uint32_t freq_hz);/* 发声 */

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif
#endif /*__ GPIO_H__ */

