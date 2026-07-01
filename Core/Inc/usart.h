/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    usart.h
  * @brief   This file contains all the function prototypes for
  *          the usart.c file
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
#ifndef __USART_H__
#define __USART_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"


/* USER CODE BEGIN Includes */
#define SERVO_3606_ID 1
#define SERVO_3606_Broadcast_ID 0xFE
#define SERVO_3606_READ_LEN 23
/* USER CODE END Includes */

#define SERVO_RX_BUF_SIZE 256

typedef enum {
    SERVO_STATE_HEADER1,     /* 等待第一个 0xFF */
    SERVO_STATE_HEADER2,     /* 等待第二个 0xFF */
    SERVO_STATE_ID,          /* 接收 ID */
    SERVO_STATE_LENGTH,      /* 接收数据长度 */
    SERVO_STATE_STATUS,      /* 接收状态码 */
    SERVO_STATE_PAYLOAD,     /* 接收 指令/状态码 + 参数 */
    SERVO_STATE_CHECKSUM     /* 接收校验和 */
} ServoParseState_e;

typedef struct 
{
    /* 解析相关 */	
    /* 解析相关 */
    ServoParseState_e state;
    uint8_t           payload_idx;
    uint8_t           payload_len;
    uint32_t          last_rx_tick;
    volatile uint8_t  frame_ready;
    //uint8_t           frame_buf[SERVO_RX_BUF_SIZE];  /* 完整帧缓冲 */
    uint8_t           frame_data[SERVO_RX_BUF_SIZE]; /* 当前帧数据 */
    uint16_t          frame_len;                      /* 帧总长度 */
    uint8_t           crc_buf;                         /* 校验和 */

    uint8_t            frame[SERVO_RX_BUF_SIZE];  /* 完整帧缓冲 */  

	 int16_t position;  /* 读取到的位置 */
	 int16_t speed;     /* 读取到的速度 */
	 int16_t load;      /* 读取到的负载 */
   uint8_t voltage;   /* 读取到的电压 */
   uint8_t temp;      /* 读取到的温度 */
   uint8_t w_flag;     /*异步写标志 */
   uint8_t status;   /* 读取到的状态 */
   uint8_t m_flag;     /* 移动标志 */
   int16_t target_position;   /* 目标位置 */
   int16_t current;      /* 当前电流 */

	// uint8_t servo_torque_en; /* 力矩开关 */
	// uint8_t servo_setforce; /* 力矩大小 */
	// uint8_t	usart_error;
	// uint8_t g_rxbuf[SERVO_RX_BUF_SIZE];       /* 串口接收缓存 */
	// uint8_t end_idx;                           /* 串口接收长度 */
	// uint8_t status_tx;                         /* 发送状态 */
	// uint16_t cur_idx;                          /* 当前接收索引 */
	// uint32_t cnt;                              /* 【保留】仅用于定时器计数，不再用于时间片判断 */
  // uint8_t comm_ready;
}_SERVO;
extern _SERVO SERVO; 


/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

void MX_USART3_UART_Init(void);
void MX_USART1_UART_Init(void);

int MOTOR_USART_Read_Data(uint8_t *nDat, int nLen);

/* USER CODE BEGIN Prototypes */

extern UART_HandleTypeDef huart3;

extern UART_HandleTypeDef huart1;
/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __USART_H__ */

