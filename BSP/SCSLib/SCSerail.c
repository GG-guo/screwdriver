/*
 * SCServo.c
 */
#include <stdint.h>
//#include "./SYSTEM/usart/usart.h"

uint8_t wBuf[128];
uint8_t wLen = 0;

void ftUart_Send(uint8_t *nDat, int nLen);
int ftUart_Read(uint8_t *nDat, int nLen);
void ftBus_Delay(void);

//UART
int readSCS(unsigned char *nDat, int nLen)
{	
	//return MOTOR_USART_Read_Data(nDat, nLen);	
    return 0;
}

//UART
int writeSCS(unsigned char *nDat, int nLen)
{
	while(nLen--){
		if(wLen<sizeof(wBuf)){
			wBuf[wLen] = *nDat;
			wLen++;
			nDat++;
		}
	}
	return wLen;
}


int writeByteSCS(unsigned char bDat)
{
	if(wLen<sizeof(wBuf)){
		wBuf[wLen] = bDat;
		wLen++;
	}
	return wLen;
}

void rFlushSCS()
{
	ftBus_Delay();
}


void wFlushSCS()
{
	if(wLen){
		//MOTOR_USART_Send_Data(wBuf, wLen);
		wLen = 0;
	}
}

/*uint8_t HLS_Servo_SyncRead(const uint8_t *servo_ids, uint8_t servo_cnt, UART_HandleTypeDef *huart)
{
    if (servo_ids == NULL || servo_cnt == 0 || servo_cnt > 14) {
        return 1;
    }

    uint8_t tx_buf[22] = {0};
    uint8_t tx_len = 8 + servo_cnt;

    tx_buf[0] = 0xFF;
    tx_buf[1] = 0xFF;
    tx_buf[2] = 0xFE;
    tx_buf[3] = servo_cnt + 4;
    tx_buf[4] = 0x82;
    tx_buf[5] = 0x38;
    tx_buf[6] = 2;

    for (uint8_t i = 0; i < servo_cnt; i++) {
        tx_buf[7 + i] = servo_ids[i];
    }
    tx_buf[7 + servo_cnt] = HLS_CalcCheckSum(&tx_buf[2], 5 + servo_cnt);

    HAL_UART_Transmit(huart, tx_buf, tx_len, 10);
    return 0;
}*/


