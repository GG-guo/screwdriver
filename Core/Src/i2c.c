/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    i2c.c
  * @brief   This file provides code for the configuration
  *          of the I2C instances.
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
#include "i2c.h"

/* USER CODE BEGIN 0 */

/* I2C 读写超时时间 (ms) */
#define CW2015_I2C_TIMEOUT    100U

I2C_HandleTypeDef hi2c1;

/* ----------------------------------------------------------------------------
 *  电池模型 (BATINFO)  ——  64 字节
 *
 *  !!! 重要 !!!
 *  下面这组数据只是一个占位示例。它必须替换为与你实际使用的电池匹配的模型，
 *  否则电量(SOC)估算会严重不准。正确的模型需要用 CellWise 官方上位机工具，
 *  根据电池厂商提供的放电曲线导出后填入此处。
 * --------------------------------------------------------------------------*/
static const uint8_t cw2015_bat_profile[CW2015_BATINFO_SIZE] =
{
  0x15, 0x7E, 0x69, 0x65, 0x66, 0x68, 0x68, 0x67,
  0x68, 0x66, 0x6A, 0x68, 0x4F, 0x39, 0x21, 0x1C,
  0x16, 0x12, 0x0E, 0x0D, 0x12, 0x16, 0x21, 0x31,
  0x3E, 0x44, 0x0C, 0xCD, 0x32, 0x53, 0x59, 0x66,
  0x66, 0x67, 0x65, 0x6A, 0x3E, 0x18, 0x76, 0x46,
  0x4D, 0x57, 0x65, 0x9F, 0xAC, 0xB4, 0x9C, 0x9C,
  0xA0, 0x10, 0x00, 0xB4, 0x00, 0x00, 0x00, 0x00,
  0x00, 0x00, 0x64, 0x16, 0x73, 0x9D, 0xB4, 0x35,
};

/* ---- 底层寄存器读写 (基于 HAL Mem 接口, 8bit 寄存器地址) ---- */

static HAL_StatusTypeDef CW2015_WriteReg(uint8_t reg, uint8_t val)
{
  return HAL_I2C_Mem_Write(&hi2c1, CW2015_I2C_ADDR, reg,
                           I2C_MEMADD_SIZE_8BIT, &val, 1, CW2015_I2C_TIMEOUT);
}

static HAL_StatusTypeDef CW2015_ReadReg(uint8_t reg, uint8_t *val)
{
  return HAL_I2C_Mem_Read(&hi2c1, CW2015_I2C_ADDR, reg,
                          I2C_MEMADD_SIZE_8BIT, val, 1, CW2015_I2C_TIMEOUT);
}

static HAL_StatusTypeDef CW2015_ReadRegs(uint8_t reg, uint8_t *buf, uint16_t len)
{
  return HAL_I2C_Mem_Read(&hi2c1, CW2015_I2C_ADDR, reg,
                          I2C_MEMADD_SIZE_8BIT, buf, len, CW2015_I2C_TIMEOUT);
}

/* 写入并校验电池模型, 然后置位 UPDATE_FLG 并快速启动一次 */
static HAL_StatusTypeDef CW2015_UpdateProfile(void)
{
  uint8_t i, rd;

  /* 1. 逐字节写入电池模型 */
  for (i = 0; i < CW2015_BATINFO_SIZE; i++)
  {
    if (CW2015_WriteReg(CW2015_REG_BATINFO + i, cw2015_bat_profile[i]) != HAL_OK)
      return HAL_ERROR;
  }

  /* 2. 回读校验, 确保写入成功 */
  for (i = 0; i < CW2015_BATINFO_SIZE; i++)
  {
    if (CW2015_ReadReg(CW2015_REG_BATINFO + i, &rd) != HAL_OK)
      return HAL_ERROR;
    if (rd != cw2015_bat_profile[i])
      return HAL_ERROR;
  }

  /* 3. 写 CONFIG: 报警阈值 + 模型更新标志 */
  if (CW2015_WriteReg(CW2015_REG_CONFIG,
                      CW2015_CONFIG_ATHD | CW2015_CONFIG_UPDATE_FLG) != HAL_OK)
    return HAL_ERROR;

  /* 4. 快速启动, 使新模型立即生效 */
  if (CW2015_WriteReg(CW2015_REG_MODE,
                      CW2015_MODE_QSTRT | CW2015_MODE_NORMAL) != HAL_OK)
    return HAL_ERROR;
  HAL_Delay(10);
  if (CW2015_WriteReg(CW2015_REG_MODE, CW2015_MODE_NORMAL) != HAL_OK)
    return HAL_ERROR;

  return HAL_OK;
}

/* USER CODE END 0 */


/* I2C1 init function */
void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.ClockSpeed = 100000;
  hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

}

void HAL_I2C_MspInit(I2C_HandleTypeDef* i2cHandle)
{

  GPIO_InitTypeDef GPIO_InitStruct = {0};
  if(i2cHandle->Instance==I2C1)
  {
  /* USER CODE BEGIN I2C1_MspInit 0 */

  /* USER CODE END I2C1_MspInit 0 */

    __HAL_RCC_GPIOB_CLK_ENABLE();
    /**I2C1 GPIO Configuration
    PB6     ------> I2C1_SCL
    PB7     ------> I2C1_SDA
    */
    GPIO_InitStruct.Pin = GPIO_PIN_6|GPIO_PIN_7;
    GPIO_InitStruct.Mode = GPIO_MODE_AF_OD;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
    HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);

    /* I2C1 clock enable */
    __HAL_RCC_I2C1_CLK_ENABLE();
  /* USER CODE BEGIN I2C1_MspInit 1 */

  /* USER CODE END I2C1_MspInit 1 */
  }
}

void HAL_I2C_MspDeInit(I2C_HandleTypeDef* i2cHandle)
{
  
  if(i2cHandle->Instance==I2C1)
  {
  /* USER CODE BEGIN I2C1_MspDeInit 0 */

  /* USER CODE END I2C1_MspDeInit 0 */
    /* Peripheral clock disable */
    __HAL_RCC_I2C1_CLK_DISABLE();

    /**I2C1 GPIO Configuration
    PB6     ------> I2C1_SCL
    PB7     ------> I2C1_SDA
    */
    HAL_GPIO_DeInit(GPIOB, GPIO_PIN_6);

    HAL_GPIO_DeInit(GPIOB, GPIO_PIN_7);

  /* USER CODE BEGIN I2C1_MspDeInit 1 */

  /* USER CODE END I2C1_MspDeInit 1 */
  }
}

/* USER CODE BEGIN 1 */

/**
  * @brief  CW2015 初始化
  *         检测器件 -> 唤醒 -> 若电池模型未写入或不一致则写入 -> 等待首次有效电量
  * @retval HAL_OK 成功, HAL_ERROR 失败(器件无应答/通信错误)
  */
HAL_StatusTypeDef CW2015_Init(void)
{
  uint8_t config;
  uint8_t i, rd;
  uint8_t need_update = 0;

  /* 1. 探测器件是否在线 */
  if (HAL_I2C_IsDeviceReady(&hi2c1, CW2015_I2C_ADDR, 3, CW2015_I2C_TIMEOUT) != HAL_OK)
    return HAL_ERROR;

  /* 2. 唤醒(若处于睡眠) */
  if (CW2015_WakeUp() != HAL_OK)
    return HAL_ERROR;

  /* 3. 读 CONFIG, 判断电池模型是否已写入 */
  if (CW2015_ReadReg(CW2015_REG_CONFIG, &config) != HAL_OK)
    return HAL_ERROR;

  if ((config & CW2015_CONFIG_UPDATE_FLG) == 0)
  {
    need_update = 1;          /* 从未写入过 */
  }
  else
  {
    /* 已写过, 但仍逐字节比对, 防止与当前固件模型不一致 */
    for (i = 0; i < CW2015_BATINFO_SIZE; i++)
    {
      if (CW2015_ReadReg(CW2015_REG_BATINFO + i, &rd) != HAL_OK)
        return HAL_ERROR;
      if (rd != cw2015_bat_profile[i])
      {
        need_update = 1;
        break;
      }
    }
  }

  if (need_update)
  {
    if (CW2015_UpdateProfile() != HAL_OK)
      return HAL_ERROR;
  }

  /* 4. 等待芯片完成首次电量估算 (上电/快启后需要约几十~上百 ms) */
  HAL_Delay(100);

  return HAL_OK;
}

/**
  * @brief  读取芯片版本号
  */
HAL_StatusTypeDef CW2015_ReadVersion(uint8_t *version)
{
  if (version == NULL)
    return HAL_ERROR;
  return CW2015_ReadReg(CW2015_REG_VERSION, version);
}

/**
  * @brief  读取电池电压
  * @param  mv  输出, 单位 mV
  */
HAL_StatusTypeDef CW2015_ReadVoltage(uint16_t *mv)
{
  uint8_t  buf[2];
  uint32_t code;

  if (mv == NULL)
    return HAL_ERROR;

  if (CW2015_ReadRegs(CW2015_REG_VCELL, buf, 2) != HAL_OK)
    return HAL_ERROR;

  /* 14bit ADC, 1 LSB = 305uV */
  code = (((uint32_t)buf[0] << 8) | buf[1]) & 0x3FFFU;
  *mv  = (uint16_t)((code * CW2015_VCELL_LSB_UV) / 1000U);

  return HAL_OK;
}

/**
  * @brief  读取剩余电量(SOC)
  * @param  soc  输出, 单位 %, 范围 0~100
  */
HAL_StatusTypeDef CW2015_ReadSOC(uint8_t *soc)
{
  uint8_t buf[2];

  if (soc == NULL)
    return HAL_ERROR;

  if (CW2015_ReadRegs(CW2015_REG_SOC, buf, 2) != HAL_OK)
    return HAL_ERROR;

  /* buf[0] 为整数百分比, buf[1] 为小数部分(/256), 此处只取整数 */
  *soc = (buf[0] > 100U) ? 100U : buf[0];

  return HAL_OK;
}

/**
  * @brief  读取剩余可用时间(RRT)
  * @param  minutes  输出, 单位 分钟
  */
HAL_StatusTypeDef CW2015_ReadRRT(uint16_t *minutes)
{
  uint8_t buf[2];

  if (minutes == NULL)
    return HAL_ERROR;

  if (CW2015_ReadRegs(CW2015_REG_RRT_ALERT, buf, 2) != HAL_OK)
    return HAL_ERROR;

  /* bit15 为报警标志位, bit[12:0] 为剩余时间(分钟) */
  *minutes = (uint16_t)((((uint16_t)buf[0] << 8) | buf[1]) & 0x1FFFU);

  return HAL_OK;
}

/**
  * @brief  进入睡眠模式(典型电流 < 1uA, 停止电量计量)
  */
HAL_StatusTypeDef CW2015_Sleep(void)
{
  return CW2015_WriteReg(CW2015_REG_MODE, CW2015_MODE_SLEEP);
}

/**
  * @brief  退出睡眠, 恢复正常计量
  */
HAL_StatusTypeDef CW2015_WakeUp(void)
{
  return CW2015_WriteReg(CW2015_REG_MODE, CW2015_MODE_NORMAL);
}

/**
  * @brief  快速启动: 强制芯片立即重新估算电量
  *         (电池热插拔或长时间断电后调用, 可加快 SOC 收敛)
  */
HAL_StatusTypeDef CW2015_QuickStart(void)
{
  if (CW2015_WriteReg(CW2015_REG_MODE,
                      CW2015_MODE_QSTRT | CW2015_MODE_NORMAL) != HAL_OK)
    return HAL_ERROR;
  HAL_Delay(10);
  return CW2015_WriteReg(CW2015_REG_MODE, CW2015_MODE_NORMAL);
}

/* USER CODE END 1 */
