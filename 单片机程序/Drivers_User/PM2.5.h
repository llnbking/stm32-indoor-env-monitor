#ifndef __PM2_H
#define __PM2_H


#include "main.h"
#include "delay.h"
#include "adc.h"

// 定义传感器连接引脚
#define LED_POWER_PIN    GPIO_PIN_14    // 传感器LED控制引脚
#define LED_POWER_PORT   GPIOC      // 控制引脚所在端口

#define DUST_PIN_CHANNEL ADC_CHANNEL_5  // 传感器模拟输出连接的ADC通道(通道0)


void PM25_Init(void);
uint32_t readDustValue(void);

#endif
