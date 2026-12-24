#include "PM2.5.h"

/**
  * @brief  读取粉尘浓度原始值
  * @note   根据传感器时序要求控制LED并读取ADC值
  * @param  None
  * @retval uint32_t: 返回ADC读取的原始值(0-4095)
  */
uint32_t readDustValue(void)
{

  uint32_t dustVal = 0;           // 存储读取的粉尘浓度原始值
 
  // 1. 打开传感器LED
  HAL_GPIO_WritePin(LED_POWER_PORT, LED_POWER_PIN, GPIO_PIN_RESET);
  
  // 2. 等待LED稳定(280us后读取数据最准确)
  delay_us(280);

  // 3. 启动ADC转换并读取数据

  dustVal = adc_get_result(DUST_PIN_CHANNEL); // 获取12位ADC值(0-4095)
  

  // 4. 完成读取后保持短时间开启
  delay_us(40);
  
  // 5. 关闭LED，进入休眠状态
  HAL_GPIO_WritePin(LED_POWER_PORT, LED_POWER_PIN, GPIO_PIN_SET);
  //  delay_us(offTime);

  return dustVal;
}

void PM25_Init(void)
{
	__HAL_RCC_GPIOA_CLK_ENABLE();
	__HAL_RCC_GPIOB_CLK_ENABLE();
	
	GPIO_InitTypeDef GPIO_InitStruct = {0};
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_NOPULL;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	GPIO_InitStruct.Pin  = LED_POWER_PIN;
	
	HAL_GPIO_Init(LED_POWER_PORT, &GPIO_InitStruct);
	
	HAL_GPIO_WritePin(LED_POWER_PORT, LED_POWER_PIN, GPIO_PIN_SET);
}