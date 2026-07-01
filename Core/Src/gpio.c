/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    gpio.c
  * @brief   This file provides code for the configuration
  *          of all used GPIO pins.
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
#include "gpio.h"

/* USER CODE BEGIN 0 */

/* PC13 蜂鸣器软件 PWM 使用的定时器 (TIM2 已被 HAL 时基占用, 这里用 TIM3) */
static TIM_HandleTypeDef htim_buz;

/* 返回 TIM3 的输入时钟频率 (考虑 APB1 预分频, 预分频>1 时定时器时钟翻倍) */
static uint32_t Buzzer_GetTimerClk(void)
{
  uint32_t pclk1 = HAL_RCC_GetPCLK1Freq();

  if ((RCC->CFGR & RCC_CFGR_PPRE1) == 0U)
  {
    return pclk1;          /* APB1 不分频 */
  }
  return pclk1 * 2U;       /* APB1 分频, 定时器时钟 = 2 x PCLK1 */
}

/* 根据目标方波频率设置 TIM3 自动重装值 (中断频率 = 2 x freq) */
static void Buzzer_SetFreq(uint32_t freq_hz)
{
  uint32_t arr;

  if (freq_hz < 100U)    freq_hz = 100U;     /* 限幅, 防止除零/溢出 */
  if (freq_hz > 20000U)  freq_hz = 20000U;

  /* 计数时钟固定为 1MHz (PSC 在 Init 中设定), 翻转两次为一个周期 */
  arr = (1000000U / (2U * freq_hz)) - 1U;

  __HAL_TIM_SET_AUTORELOAD(&htim_buz, arr);
  __HAL_TIM_SET_COUNTER(&htim_buz, 0U);
}

/* USER CODE END 0 */

/*----------------------------------------------------------------------------*/
/* Configure GPIO                                                             */
/*----------------------------------------------------------------------------*/
/* USER CODE BEGIN 1 */

/* USER CODE END 1 */

/** Configure pins as
        * Analog
        * Input
        * Output
        * EVENT_OUT
        * EXTI
*/
void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2, GPIO_PIN_SET);

  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_15, GPIO_PIN_RESET);
  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_9, GPIO_PIN_SET);


  /*Configure GPIO pins : PC13*/
  GPIO_InitStruct.Pin = GPIO_PIN_13;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pins : PA0 PA1 PA2 */
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_15;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  LED1_OFF;
  LED2_OFF; 
  LED3_OFF;
  SOLENOID_OFF;
  BUZ_OFF;

  /*Configure GPIO pins : PA5 PA6 */
  GPIO_InitStruct.Pin = GPIO_PIN_5|GPIO_PIN_6|GPIO_PIN_8;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /*Configure GPIO pins : PB9*/
  GPIO_InitStruct.Pin = GPIO_PIN_9;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

  SERVO_ON;



}

/* USER CODE BEGIN 2 */

/**
  * @brief  初始化 PC13 蜂鸣器软件 PWM (TIM3, 计数时钟 1MHz)
  * @note   只初始化定时器, 不发声; 需在 MX_GPIO_Init() 之后调用一次。
  *         PC13 引脚已在 MX_GPIO_Init() 中配置为推挽输出。
  */
void Buzzer_PWM_Init(void)
{
  uint32_t psc;

  __HAL_RCC_TIM3_CLK_ENABLE();

  /* 预分频, 使计数时钟 = 1MHz */
  psc = (Buzzer_GetTimerClk() / 1000000U) - 1U;

  htim_buz.Instance               = TIM3;
  htim_buz.Init.Prescaler         = psc;
  htim_buz.Init.CounterMode       = TIM_COUNTERMODE_UP;
  htim_buz.Init.Period            = (1000000U / (2U * BUZ_DEFAULT_FREQ)) - 1U;
  htim_buz.Init.ClockDivision     = TIM_CLOCKDIVISION_DIV1;
  htim_buz.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim_buz) != HAL_OK)
  {
    Error_Handler();
  }

  /* 配置 TIM3 中断 (优先级低于 TIM2 时基) */
  HAL_NVIC_SetPriority(TIM3_IRQn, 5, 0);
  HAL_NVIC_EnableIRQ(TIM3_IRQn);

  BUZ_OFF;   /* 确保上电静音 */
}

/**
  * @brief  反初始化 PC13 蜂鸣器软件 PWM
  * @note   停止发声 -> 关闭 TIM3 中断 -> 反初始化定时器 -> 关闭 TIM3 时钟。
  *         PC13 仍保持普通推挽输出并置为静音电平。
  */
void Buzzer_PWM_Deinit(void)
{
  /* 1. 停止计数并关闭更新中断 */
  __HAL_TIM_DISABLE(&htim_buz);
  __HAL_TIM_DISABLE_IT(&htim_buz, TIM_IT_UPDATE);

  /* 2. 关闭 NVIC 中断, 清除可能挂起的中断 */
  HAL_NVIC_DisableIRQ(TIM3_IRQn);
  HAL_NVIC_ClearPendingIRQ(TIM3_IRQn);

  /* 3. 反初始化定时器外设 */
  HAL_TIM_Base_DeInit(&htim_buz);

  /* 4. 关闭 TIM3 时钟 */
  __HAL_RCC_TIM3_CLK_DISABLE();

  /* 5. 引脚拉到静音电平 (PC13 仍为推挽输出) */
  BUZ_OFF;
}

/**
  * @brief  以指定频率持续发声
  * @param  freq_hz  方波频率, 单位 Hz (典型 4000)
  */
void Buzzer_On(uint32_t freq_hz)
{
  Buzzer_SetFreq(freq_hz);

  /* 使能更新中断并启动计数 */
  __HAL_TIM_CLEAR_FLAG(&htim_buz, TIM_FLAG_UPDATE);
  __HAL_TIM_ENABLE_IT(&htim_buz, TIM_IT_UPDATE);
  __HAL_TIM_ENABLE(&htim_buz);
}

/**
  * @brief  停止发声
  */
void Buzzer_Off(void)
{
  __HAL_TIM_DISABLE(&htim_buz);
  __HAL_TIM_DISABLE_IT(&htim_buz, TIM_IT_UPDATE);
  BUZ_OFF;   /* 引脚拉到静音电平 */
}

/**
  * @brief  阻塞式蜂鸣: 响 ms 毫秒后自动停止
  * @param  freq_hz  方波频率, 单位 Hz
  * @param  ms       持续时间, 单位 ms
  */
/*void Buzzer_Beep(uint32_t freq_hz)
{
  Buzzer_On(freq_hz);
 // HAL_Delay(ms);
 // Buzzer_Off();
}*/

/**
  * @brief  TIM3 中断服务函数: 翻转 PC13 产生方波
  * @note   直接处理 UPDATE 标志, 不经过 HAL 回调分发, 避免与 main.c 中
  *         TIM2 的 HAL_TIM_PeriodElapsedCallback 混用。
  */
void TIM3_IRQHandler(void)
{
  if (__HAL_TIM_GET_FLAG(&htim_buz, TIM_FLAG_UPDATE) != RESET)
  {
    if (__HAL_TIM_GET_IT_SOURCE(&htim_buz, TIM_IT_UPDATE) != RESET)
    {
      __HAL_TIM_CLEAR_IT(&htim_buz, TIM_IT_UPDATE);
      HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);
    }
  }
}

/* USER CODE END 2 */
