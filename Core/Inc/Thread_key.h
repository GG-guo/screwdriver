#ifndef __THREAD_KEY_H__
#define __THREAD_KEY_H__

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

#define KEY_K1					(1<< 0)
#define KEY_K2					(1<< 1)
#define KEY_K3					(1<< 2)						//同级菜单向下切换。
#define KEY_K1_L				(KEY_K1 | 0x80)			//长按
#define KEY_K2_L				(KEY_K2 | 0x80)			//长按
#define KEY_K3_L				(KEY_K3 | 0x80)		//长按
#define KEY_K2_UP				(KEY_K2 | 0x40)			//松开（K2按住正转、松开停止）
#define KEY_K3_UP				(KEY_K3 | 0x40)			//松开（K3按住反转、松开停止）

#define TIME_SCAN				(10)						//按键扫描周期。
#define TIME_SKEY_MIN			(60/TIME_SCAN)				//短按的最小时长，即超过该时长。以抬起后，判断按下时间是否满足短按最小时间，满足则按键短按有效。
#define TIME_LKEY_MIN			(1500/TIME_SCAN)			//长按的最小时长，即超过该时长，认为是长按...

typedef struct _KEY{
	uint8_t idx;					//按键索引：1~4
	uint8_t sta_pre;				//上次状态（DN，UP）
	uint8_t sta_cur;				//本次状态（DN，UP）
	uint8_t dn_10ms;				//处于按下--抬起间的时长（单位是10ms，即按键扫描时间），发送长按消息后，清零。
	uint16_t dn_hold_10ms;			//按下保持时长，发送长按消息后，不清零。
	uint8_t has_buz;				//是否发出了按键音：0---未发出
	
}KEY;

typedef struct _KVAL{
	uint16_t val;					//键值：MSB--短，长，组合，LSB--键值的位或。
	uint16_t val_pre;				//上次键值。
}KVAL;



void KeyTaskFunc(void const * argument);

#ifdef __cplusplus
}
#endif
#endif /*__ THREAD_KEY_H__ */