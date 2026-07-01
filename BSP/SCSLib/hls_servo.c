/**
  ******************************************************************************
  * @file           : hls_servo.c
  * @brief          : HLS��������� - ����+�жϽ���ģʽ
  ******************************************************************************
  */

#include "hls_servo.h"
#include <string.h>
//#include "./SYSTEM/usart/usart.h"
#include "usart.h"
#include "main.h"
/* ========================== ˽�к��� ========================== */

/**
 * @brief  ����SCSЭ��У��� (ȡ�����)
 */
static uint8_t HLS_CalcCheckSum(const uint8_t *data, uint8_t len) {
    uint8_t sum = 0;
    for (uint8_t i = 0; i < len; i++) {
        sum += data[i];
    }
    return ~sum;
}


//static uint8_t calc_checksum(const uint8_t *data, uint8_t len)
//{
//    uint8_t sum = 0;
//    for (uint8_t i = 0; i < len; i++) {
//        sum += data[i];
//    }
//    return ~sum;
//}



/* ========================== ����ͨ�ź��� ========================== */

/**
 * @brief  PING���
 */
uint8_t HLS_Servo_Ping(uint8_t servo_id, UART_HandleTypeDef *huart)
{
    uint8_t tx_buf[6] = {0xFF, 0xFF, servo_id, 0x02, HLS_CMD_PING, 0x00};
    tx_buf[5] = HLS_CalcCheckSum(&tx_buf[2], 3);
    HAL_UART_Transmit(huart, tx_buf, sizeof(tx_buf), 10);
    return 0;
}

/**
 * @brief  ������ڴ�����
 */
uint8_t HLS_Servo_ReadData(uint8_t servo_id, uint8_t addr, uint8_t len, UART_HandleTypeDef *huart)
{
    uint8_t tx_buf[8] = {0xFF, 0xFF, servo_id, 0x04, HLS_CMD_READ_DATA, addr, len, 0x00};
    tx_buf[7] = HLS_CalcCheckSum(&tx_buf[2], 5);
   // FF FF 01 04 02 38 11 AF
   // uint8_t tx_buf[8] = {0xFF, 0xFF,0x01, 0x04, 0x02, 0x38, 0x11, 0xAF};
    HAL_UART_Transmit(huart, tx_buf, sizeof(tx_buf), 10);
    return 0;
}

/**
 * @brief  д����ڴ�����
 */
uint8_t HLS_Servo_WriteData(uint8_t servo_id, uint8_t addr, uint8_t len, const uint8_t *data, UART_HandleTypeDef *huart)
{
    if (len == 0 || data == NULL || len > 16) {
        return 1;
    }

    uint8_t tx_buf[24] = {0};
    uint8_t tx_len = 7 + len;

    tx_buf[0] = 0xFF;
    tx_buf[1] = 0xFF;
    tx_buf[2] = servo_id;
    tx_buf[3] = len + 3;
    tx_buf[4] = HLS_CMD_WRITE_DATA;
    tx_buf[5] = addr;
    memcpy(&tx_buf[6], data, len);
    tx_buf[6 + len] = HLS_CalcCheckSum(&tx_buf[2], len + 4);

    HAL_UART_Transmit(huart, tx_buf, tx_len, 10);
    return 0;
}

/**
 * @brief  У׼���
 */
uint8_t HLS_Servo_Calibrate(uint8_t servo_id, int16_t calib_pos, UART_HandleTypeDef *huart)
{
    uint8_t tx_buf[8] = {0xFF, 0xFF, servo_id, 0x02, HLS_CMD_CALIBRATE, 0x00, 0x00, 0x00};

    if (calib_pos != 0) {
        tx_buf[3] = 0x04;
        tx_buf[5] = calib_pos & 0xFF;
        tx_buf[6] = (calib_pos >> 8) & 0xFF;
        tx_buf[7] = HLS_CalcCheckSum(&tx_buf[2], 5);
        HAL_UART_Transmit(huart, tx_buf, 8, 10);
    } else {
        tx_buf[5] = HLS_CalcCheckSum(&tx_buf[2], 3);
        HAL_UART_Transmit(huart, tx_buf, 6, 10);
    }

    return 0;
}

/* ========================== λ�ö�ȡ���� ========================== */

/**
 * @brief  ��ȡ�����ǰλ��
 */
uint8_t HLS_Servo_GetCurrentPos_UART(uint8_t servo_id, UART_HandleTypeDef *huart)
{
    uint8_t tx_buf[8] = {0xFF, 0xFF, servo_id, 0x04, HLS_CMD_READ_DATA, HLS_ADDR_CURRENT_POS, 0x02, 0x00};
    tx_buf[7] = HLS_CalcCheckSum(&tx_buf[2], 5);
    HAL_UART_Transmit(huart, tx_buf, sizeof(tx_buf), 10);
    return 0;
}

/* ========================== ͬ����ȡ���� ========================== */

/**
 * @brief  ͬ����ȡ������λ��
 */
uint8_t HLS_Servo_SyncRead(const uint8_t *servo_ids, uint8_t servo_cnt, UART_HandleTypeDef *huart)
{
    if (servo_ids == NULL || servo_cnt == 0 || servo_cnt > 5) {
        return 1;
    }

    uint8_t tx_buf[22] = {0};
    uint8_t tx_len = 8 + servo_cnt;

    tx_buf[0] = 0xFF;
    tx_buf[1] = 0xFF;
    tx_buf[2] = HLS_BROADCAST_ID;
    tx_buf[3] = servo_cnt + 4;
    tx_buf[4] = HLS_CMD_SYNC_READ;
    tx_buf[5] = HLS_ADDR_CURRENT_POS;
    tx_buf[6] = 6;   //��ȡ6���ֽ� ��λ�á��ٶȡ�Ť��

    for (uint8_t i = 0; i < servo_cnt; i++) {
        tx_buf[7 + i] = servo_ids[i];
    }
    tx_buf[7 + servo_cnt] = HLS_CalcCheckSum(&tx_buf[2], 5 + servo_cnt);

    HAL_UART_Transmit(huart, tx_buf, tx_len, 10);
		
		//USB_USART_Send_Data(tx_buf,tx_len);  //TEST
    return 0;
}

/* ========================== ͬ��д�뺯�� ========================== */

/**
 * @brief  ͬ��д�������
addr  �׵�ַ
data_len ���ݳ���
servo_cnt �������
servo_ids ���ID����
data д������
huart ��������
 */
uint8_t HLS_Servo_SyncWrite(uint8_t addr, uint8_t data_len, uint8_t servo_cnt, 
                            const uint8_t *servo_ids, const uint8_t *data, UART_HandleTypeDef *huart)
{
    if (data_len == 0 || servo_cnt == 0 || servo_ids == NULL || data == NULL) {
        return 1;
    }

    uint8_t tx_buf[128] = {0};
    uint8_t total_data_len = (1 + data_len) * servo_cnt; 
    uint8_t tx_len = 7 + total_data_len + 1;
    
    if (tx_len > sizeof(tx_buf)) {
        return 1;
    }

    tx_buf[0] = 0xFF;
    tx_buf[1] = 0xFF;
    tx_buf[2] = HLS_BROADCAST_ID;
    tx_buf[3] = total_data_len + 4;
    tx_buf[4] = HLS_CMD_SYNC_WRITE;
    tx_buf[5] = addr;
    tx_buf[6] = data_len;

    uint8_t idx = 7;
    for (uint8_t i = 0; i < servo_cnt; i++) {
        tx_buf[idx++] = servo_ids[i];
        memcpy(&tx_buf[idx], &data[i * data_len], data_len);
        idx += data_len;
    }

    tx_buf[idx] = HLS_CalcCheckSum(&tx_buf[2], idx - 2);

    HAL_UART_Transmit(huart, tx_buf, tx_len, 10);
    return 0;
}

/* ========================== ״̬��ȡ���� ========================== */

/**
 * @brief  ��ȡ���״̬
 */
uint8_t HLS_Servo_GetState(uint8_t servo_id, UART_HandleTypeDef *huart)
{
    uint8_t tx_buf[8] = {0xFF, 0xFF, servo_id, 0x04, HLS_CMD_READ_DATA, HLS_ADDR_SERVO_STATE, 0x01, 0x00};
    tx_buf[7] = HLS_CalcCheckSum(&tx_buf[2], 5);
    HAL_UART_Transmit(huart, tx_buf, sizeof(tx_buf), 10);
    return 0;
}

/* ========================== У׼���� ========================== */

/**
 * @brief  ��λУ׼ - ����ǰλ��У׼Ϊ2048
 */
uint8_t HLS_Servo_CalibrateCenter(uint8_t servo_id, UART_HandleTypeDef *huart)
{
    uint8_t tx_buf[6] = {0xFF, 0xFF, servo_id, 0x02, HLS_CMD_CALIBRATE, 0x00};
    tx_buf[5] = HLS_CalcCheckSum(&tx_buf[2], 3);
    HAL_UART_Transmit(huart, tx_buf, sizeof(tx_buf), 10);
    return 0;
}