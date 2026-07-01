#ifndef __THREAD_MENU_H__
#define __THREAD_MENU_H__

#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"


typedef enum{
    GEAR_1 = 0,
    GEAR_2,
    GEAR_3,
}_GEAR;

typedef struct 
{
    _GEAR gear;  /* 当前档位 */
    uint8_t Lpress_flag;  /* 长按模式 */
    uint8_t bat_version;
    uint16_t bat_voltage;
    uint8_t bat_soc;
}_MENU;
extern _MENU MENU_STR; 




void MenuTaskFunc(void const * argument);
void MotorTaskFunc(void const * argument);
void LedTaskFunc(void const * argument);
void LowPowerTaskFunc(void const * argument);
void BatTaskFunc(void const * argument);

#ifdef __cplusplus
}
#endif
#endif /*__ THREAD_MENU_H__ */