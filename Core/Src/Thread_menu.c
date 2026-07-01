#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"
#include <stdint.h>
#include <stdio.h>
#include "gpio.h"
#include "Thread_menu.h"
#include "Thread_key.h"
#include "usart.h"
#include "SCServo.h"
#include "hls_servo.h"
#include <string.h>
#include "usb_device.h"
#include "usbd_core.h"
#include "i2c.h"

extern USBD_HandleTypeDef hUsbDeviceFS;

#define LED_BLINK_STOP   0xFF    /* LED停止闪烁/清空倒计时的消息值(区别于GEAR_x) */

/* 低功耗活动时间戳：FEED_ACTIVE()/IDLE_TIMEOUT_MS 宏统一在 main.h 中定义 */
volatile uint32_t g_last_active_tick = 0;


_MENU MENU_STR ={
    .gear = GEAR_3,
    .Lpress_flag = 0,
    .bat_version = 0,
    .bat_voltage = 0,
    .bat_soc = 0,
}; 

void Servo_ParseByte(_SERVO *servo, uint8_t byte);
void Servo_ParseInit(_SERVO *servo);
void motor_init(void);
void gear_to_set_cw(_GEAR gear);
void gear_to_set_ccw(_GEAR gear);
void gear_to_set_led(_GEAR gear);
void LowPower_EnableKeyEXTI(void);
void LowPower_DisableKeyEXTI(void);
void LowPower_GpioToAnalog(void);
void SystemClock_Config(void);   /* 定义在main.c，唤醒后重配时钟用 */

/* USER CODE BEGIN Header_MenuTaskFunc */
/**
* @brief Function implementing the Menu_Task thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_MenuTaskFunc */
void MenuTaskFunc(void const * argument)
{
  uint8_t Servo_write_buf[4];
  osEvent event;
  /* USER CODE BEGIN MenuTaskFunc */
  /* Infinite loop */
  for(;;)
  {
    //osDelay(5);
    event = osMessageGet(Key_QueueHandle, osWaitForever);
    if(event.status==osEventMessage){
        switch (event.value.v){
        case KEY_K1:  
            if(MENU_STR.Lpress_flag==1){
                MENU_STR.gear++;
                if(MENU_STR.gear > GEAR_3)
                    MENU_STR.gear = GEAR_1;
                printf("press key1,Gear: %d\n", MENU_STR.gear);
                MENU_STR.Lpress_flag = 1;
                osMessagePut(Led_QueueHandle, MENU_STR.gear, 0);
            }
            else{   
                printf("press key1\n");
            }
            break;
        case KEY_K2:
            /* K2按下：开始正转 */
            printf("press key2\n");
                SOLENOID_ON;
                gear_to_set_led(MENU_STR.gear);
                gear_to_set_cw(MENU_STR.gear);
            break;
        case KEY_K2_UP:
            /* K2松开：停止 */
            printf("release key2\n");
            SOLENOID_OFF;
           //LED1_OFF;LED2_OFF;LED3_OFF;   //停止闪烁
           osMessagePut(Led_QueueHandle, LED_BLINK_STOP, 0);   //清空LED倒计时闪烁
   
           Servo_write_buf[0] = 0 & 0xFF;  // 速度
           Servo_write_buf[1] = (0 >> 8) & 0xFF;  // 
           Servo_write_buf[2] = 1000 & 0xFF;  // 扭矩
           Servo_write_buf[3] = (1000 >> 8) & 0xFF;  //

           if(osMutexWait(Servo_MutexHandle, osWaitForever)==osOK){
               HLS_Servo_WriteData(SERVO_3606_Broadcast_ID, SMS_STS_GOAL_SPEED_L, 4, Servo_write_buf, &huart3);
               osMutexRelease(Servo_MutexHandle);
           }
            break;
        case KEY_K3:
            /* K3按下：开始反转 */
            printf("press key3\n");
               SOLENOID_ON;
               gear_to_set_led(MENU_STR.gear);
               gear_to_set_ccw(MENU_STR.gear);
             break;
            break;
        case KEY_K3_UP:
            /* K3松开：停止 */
           printf("release key3\n");
           SOLENOID_OFF;
           //LED1_OFF;LED2_OFF;LED3_OFF;   //停止闪烁
           osMessagePut(Led_QueueHandle, LED_BLINK_STOP, 0);   //清空LED倒计时闪烁
           Servo_write_buf[0] = (0 & 0xFF);  // 速度
           Servo_write_buf[1] = (0>> 8) & 0xFF;  // 
           Servo_write_buf[2] = 1000 & 0xFF;  // 扭矩
           Servo_write_buf[3] = (1000 >> 8) & 0xFF;  //
           if(osMutexWait(Servo_MutexHandle, osWaitForever)==osOK){
                HLS_Servo_WriteData(SERVO_3606_Broadcast_ID, SMS_STS_GOAL_SPEED_L, 4, Servo_write_buf, &huart3);
                osMutexRelease(Servo_MutexHandle);
            }
            break;
        case KEY_K1_L:
            /* 长按：通知LED任务，按当前挡位同步闪烁5s */
            MENU_STR.Lpress_flag = 1;
            printf("Lpress key1\n");
            osMessagePut(Led_QueueHandle, MENU_STR.gear, 0);
            break;

        default:
            break;
        }

    }

  }
  /* USER CODE END MenuTaskFunc */
}


/* USER CODE BEGIN Header_MotorTaskFunc */
/**
  * @brief  Function implementing the Motor_Task thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_MotorTaskFunc */
void MotorTaskFunc(void const * argument)
{
    uint8_t len;       
    motor_init();        
  /* Infinite loop */
  for(;;)    
  {
    osDelay(500);
    if(osMutexWait(Servo_MutexHandle, osWaitForever)==osOK){
        HLS_Servo_ReadData(SERVO_3606_ID,SMS_STS_PRESENT_POSITION_L,17,&huart3);
        len = MOTOR_USART_Read_Data(SERVO.frame, SERVO_3606_READ_LEN);
        osMutexRelease(Servo_MutexHandle);
    }
    for(uint8_t i=0; i<len; i++){
        Servo_ParseByte(&SERVO, SERVO.frame[i]);
        }
    }
  /* USER CODE END MotorTaskFunc */
}



/* USER CODE BEGIN Led_TaskFunc */
/**
* @brief Function implementing the Led_Task thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_LedTaskFunc */
void LedTaskFunc(void const * argument)
{
    osEvent  event;
    uint8_t  blink_num  = 0;        /* 本次需要同步闪烁的LED个数：由挡位决定 */
    uint16_t blink_left = 0;        /* 剩余闪烁时间(ms)，长按后维持5s */
    const uint16_t BLINK_HALF = 250;/* 闪烁半周期(ms)，整周期=500ms */
  /* USER CODE BEGIN Led_TaskFunc */
  /* Infinite loop */
  for(;;)
  {
    /* 用半周期作为等待超时：既能定时翻转LED，又能及时响应新的长按消息 */
    event = osMessageGet(Led_QueueHandle, BLINK_HALF);

    if(event.status == osEventMessage){
        if(event.value.v == LED_BLINK_STOP){
            /* K2/K3松开：清空倒计时，立即停止闪烁并熄灭三灯 */
            blink_left = 0;
            blink_num  = 0;
            MENU_STR.Lpress_flag = 0;
            LED1_OFF;
            LED2_OFF;
            LED3_OFF;
        }
        else{
            /* 长按消息携带当前挡位：挡位号 = 同步闪烁的LED个数(4/5档暂不考虑) */
            switch (event.value.v){
                case GEAR_1: blink_num = 1; break;
                case GEAR_2: blink_num = 2; break;
                case GEAR_3: blink_num = 3; break;
                default:     blink_num = 3; break;  /* 4/5档先不考虑，暂按3处理 */
            }

            blink_left = 5000;          /* 重新维持5s计时 */

            /* 立即点亮参与闪烁的LED，未参与的熄灭 */
            if(blink_num >= 1) LED1_ON; else LED1_OFF;
            if(blink_num >= 2) LED2_ON; else LED2_OFF;
            if(blink_num >= 3) LED3_ON; else LED3_OFF;
        }
    }
    else if(event.status == osEventTimeout){
        if(blink_left > 0){
            /* 递减5s计时 */
            if(blink_left > BLINK_HALF) blink_left -= BLINK_HALF;
            else                        blink_left  = 0;

            if(blink_left == 0){
                MENU_STR.Lpress_flag = 0;
                /* 5s到，三灯全部熄灭 */
                LED1_OFF;
                LED2_OFF;
                LED3_OFF;
            }
            else{
                /* 参与的LED同步翻转，实现一起闪烁 */
                if(blink_num >= 1) LED1_TOGGLE();
                if(blink_num >= 2) LED2_TOGGLE();
                if(blink_num >= 3) LED3_TOGGLE();
            }
        }
    }
  }
  /* USER CODE END Led_TaskFunc */
}



/* USER CODE BEGIN Header_LowPowerTaskFunc */
/**
* @brief Function implementing the LowPower_Task thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_LowPowerTaskFunc */
void LowPowerTaskFunc(void const * argument)
{
  uint8_t stop_buf[4];

  FEED_ACTIVE();                      /* 上电先喂一次，从开机起计空闲 */

  for(;;)
  {
    osDelay(500);

    /* 还没到空闲超时：不休眠 */
    if(osKernelSysTick() - g_last_active_tick < IDLE_TIMEOUT_MS)
        continue;

    /* ===== 进入前准备(仍在调度运行，可安全使用RTOS API) ===== */
    printf("Enter Stop Mode...\n");
    /* 1.确保电机停转(速度=0)，避免带载休眠 */
    stop_buf[0] = 0;
    stop_buf[1] = 0;
    stop_buf[2] = 1000 & 0xFF;
    stop_buf[3] = (1000 >> 8) & 0xFF;
    if(osMutexWait(Servo_MutexHandle, 100) == osOK){
        HLS_Servo_WriteData(SERVO_3606_Broadcast_ID, SMS_STS_GOAL_SPEED_L, 4, stop_buf, &huart3);
        osMutexRelease(Servo_MutexHandle);
    }
    SERVO_OFF;
    SOLENOID_OFF;
    BUZ_OFF;

    Buzzer_PWM_Deinit();

    /* 2.关LED */
    LED1_OFF; LED2_OFF; LED3_OFF;

    HAL_I2C_MspDeInit(&hi2c1);

    /*if(CW2015_Sleep()!=HAL_OK){
        printf("BAT sleep err!\n");
    }*/

    /* 3.USB按断开处理：停止并反初始化(主机侧会看到设备移除) */
    USBD_Stop(&hUsbDeviceFS);
    USBD_DeInit(&hUsbDeviceFS);

    /* 4.关闭舵机串口省电 */
    HAL_UART_DeInit(&huart3);
    HAL_UART_DeInit(&huart1);

    /* 4.1 把与唤醒/状态保持无关的IO全部设为模拟浮空，消除悬空输入穿通等漏电。
           必须在 LowPower_EnableKeyEXTI() 之前调用(它随后会重配唤醒按键脚)。 */
    LowPower_GpioToAnalog();

    /* 5.打开三个按键的EXTI作为唤醒源 */
    LowPower_EnableKeyEXTI();

    /* ===== 进入Stop ===== */
    vTaskSuspendAll();                                 /* 挂起调度 */
    HAL_SuspendTick();                                 /* 停HAL时基(TIM2) */
    SysTick->CTRL &= ~SysTick_CTRL_TICKINT_Msk;        /* 关SysTick中断，避免周期性唤醒Stop */

    HAL_PWR_EnterSTOPMode(PWR_MAINREGULATOR_ON, PWR_STOPENTRY_WFI);
    /* === 任意按键EXTI在此把CPU唤醒，从下一行继续 === */
    SERVO_ON;       /* 尽早给舵机模块上电, 让其500ms启动时间与下面的时钟/外设恢复并行 */
    
    /* ===== 唤醒后恢复 ===== */
    SystemClock_Config();                              /* Stop退出后HSE/PLL被关，必须重配时钟 */
    SysTick->CTRL |= SysTick_CTRL_TICKINT_Msk;         /* 恢复SysTick中断 */
    HAL_ResumeTick();
    xTaskResumeAll();

    Buzzer_PWM_Init();

    LowPower_DisableKeyEXTI();                          /* 关掉临时EXTI，恢复按键轮询 */

    /* 重新初始化被关闭的外设 */
    MX_USART3_UART_Init();
    MX_USART1_UART_Init();

    MX_USB_DEVICE_Init();

    HAL_I2C_MspInit(&hi2c1);
    /*if(CW2015_WakeUp()!=HAL_OK){
        printf("BAT wakeup err!\n");
    }*/

    /* 舵机模块上电后约需500ms启动, 期间发命令收不到。
       这里持有舵机互斥锁等满500ms, 使其它任务(按键正反转/周期读取)在启动
       窗口内阻塞在锁上, 待舵机就绪后再放行, 避免命令丢失。
       (SERVO_ON已在唤醒处上电, 与上面的恢复流程并行, 此处为保险起见仍等满500ms) */
    if(osMutexWait(Servo_MutexHandle, osWaitForever)==osOK){
        osDelay(1000);
        osMutexRelease(Servo_MutexHandle);
    }

    FEED_ACTIVE();                                     /* 防止唤醒后立刻又休眠 */
  }
}

/* USER CODE BEGIN Header_BatTaskFunc */
/**
* @brief Function implementing the Adc_Task thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_BatTaskFunc */
void BatTaskFunc(void const * argument)
{
  /* USER CODE BEGIN BatTaskFunc */
  if(CW2015_Init()!=HAL_OK){
    printf("bat init err!\n");
  }
  else{
    printf("bat init success!\n");
  }
  if(CW2015_ReadVersion(&MENU_STR.bat_version)!=HAL_OK){
    printf("bat read version err!\n");
  }
  else {
    printf("bat version:%d!\n",MENU_STR.bat_version);
  }


  /* Infinite loop */
  for(;;)
  {
    osDelay(5000);
      if(CW2015_ReadVoltage(&MENU_STR.bat_voltage)!=HAL_OK){
        printf("bat read voltage err!\n");
      }
      else{
        printf("bat voltage:%dmv\n",MENU_STR.bat_voltage);
      }
      if(CW2015_ReadSOC(&MENU_STR.bat_soc)!=HAL_OK){
         printf("bat read soc err!\n");
      } 
      else{
        printf("bat soc:%d\n",MENU_STR.bat_soc);
      }
      if(MENU_STR.bat_soc<=20){
        Buzzer_On(4000);
      }
      else{
        Buzzer_Off();  
      }
  }
  /* USER CODE END BatTaskFunc */
}


/* 临时把K1/K2/K3配成下降沿EXTI，作为Stop模式的唤醒源 */
void LowPower_EnableKeyEXTI(void)
{
    GPIO_InitTypeDef gi = {0};

    __HAL_RCC_AFIO_CLK_ENABLE();
    __HAL_AFIO_REMAP_SWJ_NOJTAG();   /* 释放PB3(JTDO)，保留SWD调试，使K1可作EXTI */

    /* K1 = PB3 */
    gi.Pin  = GPIO_PIN_3;
    gi.Mode = GPIO_MODE_IT_FALLING;
    gi.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOB, &gi);

    /* K2 = PA5, K3 = PA6 */
    gi.Pin  = GPIO_PIN_5 | GPIO_PIN_6;
    gi.Mode = GPIO_MODE_IT_FALLING;
    gi.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(GPIOA, &gi);

    /* 优先级数值需>=configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY(=5) */
    HAL_NVIC_SetPriority(EXTI3_IRQn, 6, 0);
    HAL_NVIC_EnableIRQ(EXTI3_IRQn);
    HAL_NVIC_SetPriority(EXTI9_5_IRQn, 6, 0);
    HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);
}

/* 关掉EXTI唤醒源，引脚恢复为普通上拉输入(供按键轮询读取) */
void LowPower_DisableKeyEXTI(void)
{
    GPIO_InitTypeDef gi = {0};

    HAL_NVIC_DisableIRQ(EXTI3_IRQn);
    HAL_NVIC_DisableIRQ(EXTI9_5_IRQn);

    gi.Mode = GPIO_MODE_INPUT;
    gi.Pull = GPIO_PULLUP;

    gi.Pin = GPIO_PIN_3;
    HAL_GPIO_Init(GPIOB, &gi);
    gi.Pin = GPIO_PIN_5 | GPIO_PIN_6;
    HAL_GPIO_Init(GPIOA, &gi);

    __HAL_GPIO_EXTI_CLEAR_IT(GPIO_PIN_3 | GPIO_PIN_5 | GPIO_PIN_6);
}

/* 进入STOP前，把"与唤醒/状态保持无关"的IO全部设为模拟浮空，消除悬空CMOS输入
   穿通等零散漏电。需在 LowPower_EnableKeyEXTI() 之前调用。

   保留(不改)的引脚——这些要么需在休眠期间保持输出电平，要么是唤醒源/调试/晶振，
   要么唤醒后不会被重新初始化，若改成模拟会导致功能异常：
     输出保持 : PA0/1/2(LED熄灭=高), PA15(电磁铁=低), PB9(M_5V_EN=低), PC13(蜂鸣器=低)
     唤醒/按键: PB3(K1-EXTI), PA5/PA6(K2/K3-EXTI), PA8(K1轮询输入)
     调试/晶振: PA13/PA14(SWD), PD0/PD1(HSE晶振), PC14/PC15(预留RTC)
     I2C常开  : PB6/PB7(CW2015, 唤醒后未重配)
   被设为模拟的 USART(PA9/10,PB10/11) 与 USB(PA11/12) 引脚, 由唤醒后的
   MX_USARTx_UART_Init()/MX_USB_DEVICE_Init() 恢复。*/
void LowPower_GpioToAnalog(void)
{
    GPIO_InitTypeDef gi = {0};
    gi.Mode = GPIO_MODE_ANALOG;
    gi.Pull = GPIO_NOPULL;

    const uint16_t keepA = GPIO_PIN_0 | GPIO_PIN_1 | GPIO_PIN_2 | GPIO_PIN_5 |
                           GPIO_PIN_6 | GPIO_PIN_8 | GPIO_PIN_13| GPIO_PIN_14|
                           GPIO_PIN_15;
    const uint16_t keepB = GPIO_PIN_6 | GPIO_PIN_7 | GPIO_PIN_9;
    //const uint16_t keepB =  GPIO_PIN_9;
    //const uint16_t keepC = GPIO_PIN_13| GPIO_PIN_14| GPIO_PIN_15;
    const uint16_t keepC = GPIO_PIN_13;
    const uint16_t keepD = GPIO_PIN_0 | GPIO_PIN_1;

    gi.Pin = (uint16_t)~keepA;  HAL_GPIO_Init(GPIOA, &gi);
    gi.Pin = (uint16_t)~keepB;  HAL_GPIO_Init(GPIOB, &gi);
    gi.Pin = (uint16_t)~keepC;  HAL_GPIO_Init(GPIOC, &gi);
    gi.Pin = (uint16_t)~keepD;  HAL_GPIO_Init(GPIOD, &gi);
}

/* 按键EXTI回调：唤醒由硬件完成，这里只刷新活动时间 */
void HAL_GPIO_EXTI_Callback(uint16_t pin)
{
    (void)pin;
    FEED_ACTIVE();
}




void Servo_ParseByte(_SERVO *servo, uint8_t byte)
{
    switch (servo->state) {

    case SERVO_STATE_HEADER1:
        if (byte == 0xff) {
            servo->frame_len    = 0;
            //servo->frame_buf[servo->frame_len++] = byte;
            servo->state = SERVO_STATE_HEADER2;
        }
        break;

    case SERVO_STATE_HEADER2:
        if (byte == 0xff) {
            //servo->frame_buf[servo->frame_len++] = byte;
            servo->state = SERVO_STATE_ID;
        } else {
            servo->state = SERVO_STATE_HEADER1;
        }
        break;

    case SERVO_STATE_ID:
        servo->crc_buf = byte;
        //servo->frame_buf[servo->frame_len++] = byte;
        servo->state = SERVO_STATE_LENGTH;
        break;

    case SERVO_STATE_LENGTH:
        servo->crc_buf += byte;
        //servo->frame_buf[servo->frame_len++] = byte;
        if (byte < 2 || byte > (SERVO_RX_BUF_SIZE - 4)) {
            Servo_ParseInit(servo);
            break;
        }
        servo->payload_len = byte - 2;
        servo->payload_idx = 0;
        servo->state = SERVO_STATE_STATUS;
        break;
    case SERVO_STATE_STATUS:
        servo->crc_buf += byte;
        //servo->frame_buf[servo->frame_len++] = byte;
         servo->state = SERVO_STATE_PAYLOAD;
        break;
    case SERVO_STATE_PAYLOAD:
        servo->frame_data[servo->payload_idx]= byte;
        servo->crc_buf += byte;
        //servo->frame_buf[servo->frame_len++] = byte;
        servo->payload_idx++;
        if (servo->payload_idx >= servo->payload_len) {
            servo->state = SERVO_STATE_CHECKSUM;
        }
        break;

    case SERVO_STATE_CHECKSUM: {

        //servo->frame_buf[servo->frame_len++] = byte;
        // uint8_t sum = 0;
        // for (uint16_t i = 2; i < servo->frame_len - 1; i++) {
        //     sum += servo->frame_buf[i];
        // }
        uint8_t calc = (~servo->crc_buf) & 0xFF;

        if (calc == byte) {   //
            if(servo->payload_len==17){

            servo->position = servo->frame_data[0] | (servo->frame_data[1] << 8);  /* 读取到的位置 */
            if(servo->position&(1<<15)){
                servo->position = -(servo->position&~(1<<15));
            }
            servo->speed = servo->frame_data[2] | (servo->frame_data[3] << 8);     /* 读取到的速度 */
			if(servo->speed&(1<<15)){
				servo->speed = -(servo->speed&~(1<<15));
			}	
            servo->load = servo->frame_data[4] | (servo->frame_data[5] << 8);      /* 读取到的负载 */
			if(servo->load&(1<<10)){
				servo->load = -(servo->load&~(1<<10));
			}
			if(servo->load&(1<<10)){
				servo->load = -(servo->load&~(1<<10));
			}
            servo->voltage = servo->frame_data[6];   /* 读取到的电压 */
            servo->temp = servo->frame_data[7];      /* 读取到的温度 */
            servo->w_flag = servo->frame_data[8];     /*异步写标志 */
            servo->status = servo->frame_data[9];   /* 读取到的状态 */
            servo->m_flag = servo->frame_data[10];     /* 移动标志 */
            servo->target_position = servo->frame_data[11] | (servo->frame_data[12] << 8);   /* 目标位置 */
            if(servo->target_position&(1<<15)){
                servo->target_position = -(servo->target_position&~(1<<15));
            }
            servo->current = servo->frame_data[13] | (servo->frame_data[14] << 8);      /* 当前电流 */
            if(servo->current&(1<<15)){
                servo->current = -(servo->current&~(1<<15));
            }
            printf("Position: %d, Speed: %d, Load: %d, Voltage: %d, Temp: %d, Current: %d\n", servo->position, servo->speed, servo->load, servo->voltage, servo->temp, servo->current);         
            }
        }
        servo->state       = SERVO_STATE_HEADER1;
        servo->payload_idx = 0;
        break;
    }

    default:
        Servo_ParseInit(servo);
        break;
    }
}

void Servo_ParseInit(_SERVO *servo)
{
    servo->state        = SERVO_STATE_HEADER1;
    servo->payload_idx  = 0;
    servo->payload_len  = 0;
    servo->frame_ready  = 0;
    servo->crc_buf      = 0;
    //memset(&servo->frame_buf, 0, SERVO_RX_BUF_SIZE);
}

void motor_init(void){
    Servo_ParseInit(&SERVO);
}



//设置正转
void gear_to_set_cw(_GEAR gear){
    uint8_t Servo_write_buf[4];
    switch (gear){
        case GEAR_1:
            Servo_write_buf[0] = 80 & 0xFF;  // 速度
            Servo_write_buf[1] = (80 >> 8) & 0xFF;  // 
            Servo_write_buf[2] = 1000 & 0xFF;  // 扭矩
            Servo_write_buf[3] = (1000 >> 8) & 0xFF;  //
            break;
        case GEAR_2:
            Servo_write_buf[0] = 100 & 0xFF;  // 速度
            Servo_write_buf[1] = (100 >> 8) & 0xFF;  // 
            Servo_write_buf[2] = 1000 & 0xFF;  // 扭矩
            Servo_write_buf[3] = (1000 >> 8) & 0xFF;  //
            break;
        case GEAR_3:
            Servo_write_buf[0] = 150 & 0xFF;  // 速度
            Servo_write_buf[1] = (150 >> 8) & 0xFF;  // 
            Servo_write_buf[2] = 1000 & 0xFF;  // 扭矩
            Servo_write_buf[3] = (1000 >> 8) & 0xFF;  //
            break;
        default:
            break;
    }
    if(osMutexWait(Servo_MutexHandle, osWaitForever)==osOK){
        HLS_Servo_WriteData(SERVO_3606_Broadcast_ID, SMS_STS_GOAL_SPEED_L,4, Servo_write_buf, &huart3);
        osMutexRelease(Servo_MutexHandle);
    }
}

//设置反转
void gear_to_set_ccw(_GEAR gear){
    uint8_t Servo_write_buf[4];
    switch (gear){
        case GEAR_1:          //80*0.732=58.56rpm
            Servo_write_buf[0] = 80 & 0xFF;             // 速度幅值低8位
            Servo_write_buf[1] = ((80 >> 8) | 0x80) & 0xFF;  // 高8位|方向位(bit15=反转)
            Servo_write_buf[2] = 1000 & 0xFF;  // 扭矩
            Servo_write_buf[3] = (1000 >> 8) & 0xFF;  //
            break;
        case GEAR_2:        //100*0.732=73.2rpm
            Servo_write_buf[0] = 100 & 0xFF;            // 速度幅值低8位
            Servo_write_buf[1] = ((100 >> 8) | 0x80) & 0xFF; // 高8位|方向位(bit15=反转)
            Servo_write_buf[2] = 1000 & 0xFF;  // 扭矩
            Servo_write_buf[3] = (1000 >> 8) & 0xFF;  //
            break;
        case GEAR_3:          //150*0.732=110rpm
            Servo_write_buf[0] = 150 & 0xFF;            // 速度幅值低8位
            Servo_write_buf[1] = ((150 >> 8) | 0x80) & 0xFF; // 高8位|方向位(bit15=反转)
            Servo_write_buf[2] = 1000 & 0xFF;  // 扭矩
            Servo_write_buf[3] = (1000 >> 8) & 0xFF;  //
            break;
        default:
            break;
    }
    if(osMutexWait(Servo_MutexHandle, osWaitForever)==osOK){
        HLS_Servo_WriteData(SERVO_3606_Broadcast_ID, SMS_STS_GOAL_SPEED_L,4, Servo_write_buf, &huart3);
        osMutexRelease(Servo_MutexHandle);
    }
}

void gear_to_set_led(_GEAR gear){
    switch (gear){
        case GEAR_1:
            LED1_ON; LED2_OFF; LED3_OFF;
            break;
        case GEAR_2:
            LED1_ON; LED2_ON; LED3_OFF;
            break;
        case GEAR_3:
            LED1_ON; LED2_ON; LED3_ON;
            break;
        default:
            LED1_OFF; LED2_OFF; LED3_OFF;
            break;
    }   
}

/*void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    if (huart->Instance == USART3) {
		
		uint8_t byte = SERVO.g_rxbuf[SERVO.cur_idx];
		//if(SERVO.comm_ready){
		//	Servo_ParseByte(&SERVO, byte);
		//}
		SERVO.cur_idx++;
        HAL_UART_Receive_IT(&huart3, &SERVO.g_rxbuf[SERVO.cur_idx], 1);
    }
}*/
