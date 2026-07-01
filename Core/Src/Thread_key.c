#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include "Thread_key.h"
#include <stdio.h>
#include "gpio.h"

enum STA_KEY{DN=0, UP};

KEY keys[4];

KVAL key_val;

static uint8_t size_of_key_dn(uint16_t val);
static uint8_t key_val_to_index(uint16_t val);


/* USER CODE BEGIN Header_KeyTaskFunc */
/**
* @brief Function implementing the keyScan_Task thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_KeyTaskFunc */
void KeyTaskFunc(void const * argument)
{
  /* USER CODE BEGIN KeyTaskFunc */
  /* Infinite loop */
  for(;;)
  {
		osDelay(10);
		
		if(KEY_1_VALID){
			keys[1].sta_cur= DN;
			keys[1].dn_10ms++;
			keys[1].dn_hold_10ms++;
			FEED_ACTIVE();
			key_val.val|= KEY_K1;
		}
		else{
			keys[1].sta_cur= UP;
			key_val.val&= ~KEY_K1;
		}
		
		if(KEY_2_VALID){
			keys[2].sta_cur= DN;
			keys[2].dn_10ms++;
			keys[2].dn_hold_10ms++;
			FEED_ACTIVE();
			key_val.val|= KEY_K2;
		}
		else{
			keys[2].sta_cur= UP;
			key_val.val&= ~KEY_K2;
		}
		
		if(KEY_3_VALID){
			keys[3].sta_cur= DN;
			keys[3].dn_10ms++;  
			keys[3].dn_hold_10ms++;
			FEED_ACTIVE();
			key_val.val|= KEY_K3;
		}
		else{
			keys[3].sta_cur= UP;
			key_val.val&= ~KEY_K3;
		}

		//if(key_val.val)		//有任意按键按下：刷新活动时间，阻止进入休眠
			


		if(key_val.val != key_val.val_pre){
			//按键状态发生变化：按下或抬起。
			uint16_t changed= key_val.val ^ key_val.val_pre;		//发生翻转的按键位。

			//KEY_K2：按住正转，松开停止。
			if(changed & KEY_K2){
				if(key_val.val & KEY_K2){
					//printf("2Down\n");
					osMessagePut(Key_QueueHandle, KEY_K2, 0);		//按下：开始正转。
				}
				else{
					//printf("2Up\n");
					osMessagePut(Key_QueueHandle, KEY_K2_UP, 0);	//松开：停止。
				}
			}

			//KEY_K3：按住反转，松开停止。
			if(changed & KEY_K3){
				if(key_val.val & KEY_K3){
					//printf("3Down\n");
					osMessagePut(Key_QueueHandle, KEY_K3, 0);		//按下：开始反转。
				}
				else{
					//printf("3Up\n");
					osMessagePut(Key_QueueHandle, KEY_K3_UP, 0);	//松开：停止。
				}
			}

			if(0 == key_val.val){
				//所有按键抬起：判断K1是否满足短按。
				if( (keys[1].dn_10ms< TIME_LKEY_MIN) &&           //<1.5s
					(TIME_SKEY_MIN < keys[1].dn_10ms)&&             //>60ms
         			(keys[1].dn_hold_10ms< TIME_LKEY_MIN) ){    //<1.5s
					//printf("1SKey\n");
					//buz_beep(TMO_BUZ_ON);
                    osMessagePut(Key_QueueHandle, KEY_K1, 0);
				}

				keys[1].dn_10ms=0;
				keys[1].dn_hold_10ms=0;
				keys[2].dn_10ms=0;
				keys[2].dn_hold_10ms=0;
				keys[3].dn_10ms=0;
				keys[3].dn_hold_10ms=0;
			}
		}
		else{//没有变化的情况。
			//a. 没有按键
			if(0 == key_val.val){	
				//printf("No Key\n");
				continue;
			}
			//b. 保持了一段时间。
			if(KEY_K1 == key_val.val){       //仅K1支持长按；K2/K3为按住运行、松开停止，不在此处理。
				//只有K1处于按下状态：判断它的按下计时，是否满足长按。
				if(TIME_LKEY_MIN<   keys[key_val_to_index(key_val.val)].dn_10ms){
					//uartHex(key_val_to_index(key_val.val));
					//printf("LKey\n");
					//buz_beep(TMO_BUZ_ON);

                    osMessagePut(Key_QueueHandle, 0x80 | key_val.val, 0);

					keys[key_val_to_index(key_val.val)].dn_10ms= 0;	//重新计时，.dn_10ms清零，.dn_hold_10ms不清零。
					
					if(1000< keys[key_val_to_index(key_val.val)].dn_hold_10ms)
						keys[key_val_to_index(key_val.val)].dn_hold_10ms= 1000;	//限制最大值，以免wrap。
					
				}

			}
			//按下不止一个按键
		}	
		key_val.val_pre= key_val.val;
		

  }
  /* USER CODE END KeyTaskFunc */
}




/**/
static uint8_t size_of_key_dn(uint16_t val)
{
	uint8_t cnt=0;
	
	uint8_t bit_mask= 0x40;
	while(bit_mask){
		if(val & bit_mask)
			cnt++;
		
		bit_mask>>=1;
	}
	
	return cnt;	
}

/*由键值找到按键序号。
如键值为8，按键序号为4，即K4。
*/
static uint8_t key_val_to_index(uint16_t val)
{
	if(1 == val)
		return 1;
	if(2 == val)
		return 2;
	
	if(4 == val)
		return 3;
	
	return 0;
}