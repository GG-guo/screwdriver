/**
  ******************************************************************************
  * @file           : hls_servo.h
  * @brief          : HLS���������ͷ�ļ� - ����+�жϽ���ģʽ
  ******************************************************************************
  */

#ifndef HLS_SERVO_H
#define HLS_SERVO_H

#ifdef __cplusplus
extern "C" {
#endif

//#include "usart.h"
#include "main.h"
//#include "./SYSTEM/sys/sys.h"
//#include <stdint.h>

#define SERVO_CNT_TOTAL 		 5
#define SERVO_CNT_SETFORCE 	 (SERVO_CNT_TOTAL*2)
#define HLS_RESP_PER_SERVO   12
#define HLS_SYNC_RX_SIZE     (HLS_RESP_PER_SERVO * 5)  /* 7????? = 56??? */
//#define HLS_RESP_BUF_SIZE    (HLS_SYNC_RX_SIZE + 2)    /* 56 + ???? */
#define HLS_RESP_BUF_SIZE    256
/* ========================== �궨�� ========================== */

/* Э�鳣�� */
#define HLS_BROADCAST_ID        0xFE    // �㲥ID
#define HLS_SERVO_CENTER_POS    2048    // �������λ��

/* SCSЭ��ָ�� */
#define HLS_CMD_PING            0x01    // PING
#define HLS_CMD_READ_DATA       0x02    // ������
#define HLS_CMD_WRITE_DATA      0x03    // д����
#define HLS_CMD_SYNC_WRITE      0x83    // ͬ��д
#define HLS_CMD_SYNC_READ       0x82    // ͬ����
#define HLS_CMD_CALIBRATE       0x0B    // У׼

/* ����ڴ��ַ */
#define HLS_ADDR_CURRENT_POS    0x38    // ��ǰλ��
#define HLS_ADDR_SERVO_STATE    0x41    // ���״̬
#define HLS_ADDR_VOLTAGE        0x3E    // ��ѹ
#define HLS_ADDR_TEMPERATURE    0x3F    // �¶�
#define HLS_ADDR_CURRENT_LOAD   0x3C    // ��ǰ����

/* ========================== �������� ========================== */

/* ����ͨ�ź��� */
uint8_t HLS_Servo_Ping(uint8_t servo_id, UART_HandleTypeDef *huart);
uint8_t HLS_Servo_ReadData(uint8_t servo_id, uint8_t addr, uint8_t len, UART_HandleTypeDef *huart);
uint8_t HLS_Servo_WriteData(uint8_t servo_id, uint8_t addr, uint8_t len, const uint8_t *data, UART_HandleTypeDef *huart);
uint8_t HLS_Servo_Calibrate(uint8_t servo_id, int16_t calib_pos, UART_HandleTypeDef *huart);

/* λ�ö�ȡ���� */
uint8_t HLS_Servo_GetCurrentPos_UART(uint8_t servo_id, UART_HandleTypeDef *huart);

/* ͬ����ȡ���� */
uint8_t HLS_Servo_SyncRead(const uint8_t *servo_ids, uint8_t servo_cnt, UART_HandleTypeDef *huart);

/* ͬ��д�뺯�� */
uint8_t HLS_Servo_SyncWrite(uint8_t addr, uint8_t data_len, uint8_t servo_cnt, const uint8_t *servo_ids, const uint8_t *data, UART_HandleTypeDef *huart);

/* ״̬��ȡ���� */
uint8_t HLS_Servo_GetState(uint8_t servo_id, UART_HandleTypeDef *huart);

/* У׼���� */
uint8_t HLS_Servo_CalibrateCenter(uint8_t servo_id, UART_HandleTypeDef *huart);

#ifdef __cplusplus
}
#endif

#endif /* HLS_SERVO_H */
