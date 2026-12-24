#include "tb6612.h"


void Motor1_speed(uint16_t speed1)
{
	__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_3,speed1);
}

void Motor2_speed(uint16_t speed2)
{
	__HAL_TIM_SET_COMPARE(&htim3,TIM_CHANNEL_4,speed2);
}

