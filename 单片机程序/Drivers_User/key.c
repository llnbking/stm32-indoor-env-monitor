#include "key.h"

uint8_t button_states[3] = {1,1,1};


void KEY_Init(void){
 GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* GPIO端口时钟使能 */
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /* 配置PB12为上拉输入 */
  GPIO_InitStruct.Pin = BUTTON_1_PIN;
  GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
  GPIO_InitStruct.Pull = GPIO_PULLUP;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(BUTTON_1_PORT, &GPIO_InitStruct);

  /* 配置PB13为上拉输入 */
  GPIO_InitStruct.Pin = BUTTON_2_PIN;
  HAL_GPIO_Init(BUTTON_2_PORT, &GPIO_InitStruct);

  /* 配置PB14为上拉输入 */
  GPIO_InitStruct.Pin = BUTTON_3_PIN;
  HAL_GPIO_Init(BUTTON_3_PORT, &GPIO_InitStruct);


}

uint8_t KEY_SCANF(void){

	
	
	
	uint8_t i=HAL_GPIO_ReadPin(BUTTON_1_PORT, BUTTON_1_PIN);
if(    i==1   &&     button_states[0] ==0        ){
    button_states[0] =i;
    return 1;
}else{
        button_states[0] = i;
}


uint8_t j=HAL_GPIO_ReadPin(BUTTON_2_PORT, BUTTON_2_PIN);
if(    j==1   &&     button_states[1] ==0        ){
    button_states[1] =j;
    return 2;  
}else{
        button_states[1] = j;
}


uint8_t k=HAL_GPIO_ReadPin(BUTTON_3_PORT, BUTTON_3_PIN);
if(    k==1   &&     button_states[2] ==0        ){
    button_states[2] =k;
    return 3;  
}else{
        button_states[2] = k;
}

return 0;


}
