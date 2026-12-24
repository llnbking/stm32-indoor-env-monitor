#ifndef __KEY_H
#define __KEY_H	 
#include "main.h"

// 独立宏定义每个引脚及其端口
#define BUTTON_1_PIN    GPIO_PIN_11
#define BUTTON_1_PORT   GPIOA

#define BUTTON_2_PIN    GPIO_PIN_13
#define BUTTON_2_PORT   GPIOB

#define BUTTON_3_PIN    GPIO_PIN_14
#define BUTTON_3_PORT   GPIOB



void KEY_Init(void);          //按键初始化

uint8_t KEY_SCANF(void);  //返回数值1，2，3代表按键按下，0代表没有按键。

#endif 
