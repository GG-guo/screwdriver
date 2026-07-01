/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    i2c.h
  * @brief   This file contains all the function prototypes for
  *          the i2c.c file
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
#ifndef __I2C_H__
#define __I2C_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

extern I2C_HandleTypeDef hi2c1;

/* USER CODE BEGIN Private defines */

/* ============================================================================
 *  CW2015CHBD  ——  锂电池电量计 (Fuel Gauge)  挂在 I2C1 (PB6/PB7)
 * ==========================================================================*/

/* 7 位地址 0x62，HAL 使用 8 位左对齐地址 -> 0xC4 */
#define CW2015_I2C_ADDR             (0x62 << 1)

/* 寄存器地址 */
#define CW2015_REG_VERSION          0x00U   /* 芯片版本号 */
#define CW2015_REG_VCELL            0x02U   /* 0x02:0x03 14bit 电池电压 */
#define CW2015_REG_SOC              0x04U   /* 0x04 整数%, 0x05 小数(/256) */
#define CW2015_REG_RRT_ALERT        0x06U   /* 0x06:0x07 报警标志 + 剩余时间 */
#define CW2015_REG_CONFIG           0x08U   /* ATHD / UPDATE_FLG */
#define CW2015_REG_MODE             0x0AU   /* SLEEP / QUICK_START / POR */
#define CW2015_REG_BATINFO          0x10U   /* 0x10..0x3F 64 字节电池模型 */

#define CW2015_BATINFO_SIZE         64U

/* MODE 寄存器位域 */
#define CW2015_MODE_SLEEP           0xC0U   /* bit[7:6]=11 进入睡眠 */
#define CW2015_MODE_NORMAL          0x00U   /* 正常工作 */
#define CW2015_MODE_QSTRT           0x30U   /* bit[5:4]=11 快速启动 */
#define CW2015_MODE_POR             0x0FU   /* bit[3:0]=1111 上电复位 */

/* CONFIG 寄存器位域 */
#define CW2015_CONFIG_UPDATE_FLG    0x02U   /* bit[1] 电池模型已写入标志 */
#define CW2015_CONFIG_ATHD          0x00U   /* bit[7:3] 低电量报警阈值, 0=关闭 */

/* VCELL 1 LSB = 305uV */
#define CW2015_VCELL_LSB_UV         305U

/* USER CODE END Private defines */

void MX_I2C1_Init(void);

/* USER CODE BEGIN Prototypes */

/* CW2015 驱动 API —— 返回值为 HAL_StatusTypeDef (HAL_OK 表示成功) */
HAL_StatusTypeDef CW2015_Init(void);                    /* 初始化(唤醒+校验/写入电池模型) */
HAL_StatusTypeDef CW2015_ReadVersion(uint8_t  *version);/* 读版本号 */
HAL_StatusTypeDef CW2015_ReadVoltage(uint16_t *mv);     /* 读电池电压, 单位 mV */
HAL_StatusTypeDef CW2015_ReadSOC(uint8_t  *soc);        /* 读剩余电量, 单位 % (0~100) */
HAL_StatusTypeDef CW2015_ReadRRT(uint16_t *minutes);    /* 读剩余可用时间, 单位 min */
HAL_StatusTypeDef CW2015_Sleep(void);                   /* 进入睡眠(降功耗) */
HAL_StatusTypeDef CW2015_WakeUp(void);                  /* 退出睡眠 */
HAL_StatusTypeDef CW2015_QuickStart(void);              /* 快速启动重新估算电量 */

/* USER CODE END Prototypes */

#ifdef __cplusplus
}
#endif

#endif /* __I2C_H__ */

