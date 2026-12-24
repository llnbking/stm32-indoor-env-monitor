#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "oled.h"
#include "cmsis_os.h"
#include "ESP8266_01S.h"
#include "adc.h"
#include "delay.h"
#include <string.h>  
#include "usart.h"
#include "tb6612.h"
#include "key.h"
#include "dht11.h"
#include "PM2.5.h"
// 补充变量声明

#define ADC_0_NAME "fire"
#define ADC_1_NAME "MQ3"
#define ADC_4_NAME "MQ135"
#define ADC_5_NAME "fc"

char josnstr[200];
char tmp[50];
uint64_t task_count=1;
uint64_t alarm_count=0;
uint8_t ESP_STATE=1;
uint8_t temp;
uint32_t pm; 
struct dht11_Struct DHT11_Data;

uint8_t Key_Statue[3]={0,0,0};

void StartDefaultTask(void *argument) {
  for (;;) {

    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_SET);
    vTaskDelay(500);
    HAL_GPIO_WritePin(GPIOC, GPIO_PIN_13, GPIO_PIN_RESET);
    vTaskDelay(500);
}
}

/*******************************************************************/
void task(void *argument) {
	
	HAL_TIM_PWM_Start(&htim3,TIM_CHANNEL_3);
	HAL_TIM_PWM_Start(&htim3,TIM_CHANNEL_4);
		Motor1_speed(0);
		Motor2_speed(0);
	

		PM25_Init();

	
  OLED_Init();
	

	dht11_init();
/*******************************************************************/
  for ( ;;task_count++) {
		OLED_Clear();		
		
		

		
		dht11_read_data(&DHT11_Data);
		OLED_Printf(0,0,8,"温度:%d",DHT11_Data.temp);
		OLED_Printf(64,0,8,"湿度:%d",DHT11_Data.humi);
		
		
#ifdef   ADC_0_NAME
uint16_t ADC_0;
ADC_0 = 4095-adc_get_result(ADC_CHANNEL_0);
OLED_Printf(0,16,8,"%s:%d",ADC_0_NAME,ADC_0);

#endif
		
	#ifdef   ADC_1_NAME
uint16_t ADC_1;
ADC_1 = adc_get_result(ADC_CHANNEL_1);
OLED_Printf(0,32,8,"%s:%d",ADC_1_NAME,ADC_1);

#endif	

#ifdef   ADC_4_NAME
uint16_t ADC_4;
ADC_4 = adc_get_result(ADC_CHANNEL_4);
OLED_Printf(0,48,8,"%s:%d",ADC_4_NAME,ADC_4);

#endif
		
#ifdef   ADC_5_NAME
uint32_t ADC_5;
ADC_5 = readDustValue();
OLED_Printf(64,16,8,"%s:%d",ADC_5_NAME,ADC_5);

#endif	

		
		
		
	OLED_Update();
	

if (ESP_STATE==1)//发送数据
{

    memset(josnstr, 0, 200);
    strcat(josnstr, "{");
    sprintf(tmp, "\"code\":\"");
    strcat(josnstr, tmp);
    sprintf(tmp, MQTT_TOPIC);
    strcat(josnstr, tmp);
   	strcat(josnstr, "\"");
		
		sprintf(tmp,",\"temp\":%d",DHT11_Data.temp);
		strcat(josnstr,tmp);

		sprintf(tmp,",\"humi\":%d",DHT11_Data.humi);
		strcat(josnstr,tmp);



	
	
	
#ifdef   ADC_0_NAME
sprintf(tmp,",\"%s\":%d",ADC_0_NAME,ADC_0);
strcat(josnstr,tmp);
#endif
	
	
#ifdef   ADC_1_NAME
sprintf(tmp,",\"%s\":%d",ADC_1_NAME,ADC_1);
strcat(josnstr,tmp);
#endif
	
#ifdef   ADC_4_NAME
sprintf(tmp,",\"%s\":%d",ADC_4_NAME,ADC_4);
strcat(josnstr,tmp);
#endif
	
#ifdef   ADC_5_NAME
sprintf(tmp,",\"%s\":%d",ADC_5_NAME,ADC_5);
strcat(josnstr,tmp);
#endif



    strcat(josnstr, "}");
	  MQTT_PublishData(josnstr, 0);

}


if(alarm_count==task_count){     /*执行关闭报操作*/
HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, GPIO_PIN_SET);
HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_SET);
}







	vTaskDelay(1000);
  }
}

/***********************************************/
void ESP_Task(void *argument) {
KEY_Init(); 
OLED_Init();

	if (ESP_STATE==1){
	  if (WiFi_init() == 0) {
		ESP_STATE=1;
    OLED_Printf(0, 0, 8, "ESP8266 INIT OK");
    OLED_Update();
    HAL_Delay(1500);
    OLED_Clear();
} else {
    OLED_Printf(0,0,8, "ESP8266 INIT ERROR");
    OLED_Update();
    HAL_Delay(1000);
    OLED_Clear();
}
	}
	

	

  while (1) {
     if (USART2_GetRxBufferLength()) //检测接收内容
{    vTaskDelay(20);     //等待确保接收完成
				
if (strstr(USART2_RX_BUF+5,"error")) {
/*执行打开报警操作*/
HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8, GPIO_PIN_RESET);
HAL_GPIO_WritePin(GPIOB, GPIO_PIN_15, GPIO_PIN_RESET);
alarm_count=task_count + 10;
}

if (strstr(USART2_RX_BUF+5,"jdq:1")) {
HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_RESET);
}			
if (strstr(USART2_RX_BUF+5,"jdq:0")) {
HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_SET);
}	

if (strstr(USART2_RX_BUF+5,"jdq2:1")) {
HAL_GPIO_WritePin(GPIOC, GPIO_PIN_15, GPIO_PIN_RESET);
}			
if (strstr(USART2_RX_BUF+5,"jdq2:0")) {
HAL_GPIO_WritePin(GPIOC, GPIO_PIN_15, GPIO_PIN_SET);
}	


if (strstr(USART2_RX_BUF+5,"moto1:1")) {
Motor1_speed(10000);
}			
if (strstr(USART2_RX_BUF+5,"moto1:0")) {
Motor1_speed(0);
}	


if (strstr(USART2_RX_BUF+5,"moto2:1")) {
Motor2_speed(10000);
}			
if (strstr(USART2_RX_BUF+5,"moto2:0")) {
Motor2_speed(0);
}	






 
	USART2_ResetRxBuffer();		
}


switch (KEY_SCANF()){

case 1:
Key_Statue[0]=(Key_Statue[0]+1)%2;

break;

case 2:
Key_Statue[1]=(Key_Statue[1]+1)%2;

break;

case 3:
Key_Statue[2]=(Key_Statue[2]+1)%2;

break;

}


    vTaskDelay(20);
}
}

/*****************************************************************************************/
void MX_FREERTOS_Init(void) {
	
xTaskCreate(ESP_Task, "ESP", 512, NULL, osPriorityAboveNormal+3, NULL); //处理高频任务

xTaskCreate(StartDefaultTask, NULL, 128, NULL, osPriorityAboveNormal, NULL);	

xTaskCreate(task, NULL, 1024, NULL, osPriorityAboveNormal, NULL);


}
