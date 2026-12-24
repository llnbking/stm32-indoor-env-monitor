#ifndef __ESP8266_H
#define __ESP8266_H
#include <stdio.h>
#include "sys.h" 
#include "usart.h"
#define	USART2_TXBUFF_SIZE	200



/****************************/

/* 路由器配置（请改成自己的 WiFi） */
#define WIFI_SSID "YOUR_WIFI_SSID"
#define WIFI_PASS "YOUR_WIFI_PASSWORD"

/* MQTT订阅配置 */
#define MQTT_TOPIC "htbbdd"
#define ORDER_MQTT_TOPIC "htbbdd_ctrl"

/* MQTT用户配置（请改成自己的 MQTT 账号） */
#define MQTT_USER_NAME "YOUR_MQTT_USER"
#define MQTT_USER_PASS "YOUR_MQTT_PASSWORD"
#define CLIENT_ID "xxdcwecf"

/* MQTT服务器地址（请改成自己的 broker IP 与端口） */
#define SERVER_IP_ADDRESS "YOUR_SERVER_IP"
#define SERVER_IP_PORT 1883

/****************************/

/*硬件引脚RST*/

#define ESP_RST_PIN  GPIO_PIN_15
#define ESP_RST_PORT GPIOA
#define ESR_RST_CLK_ENABLE()          do{ __HAL_RCC_GPIOA_CLK_ENABLE(); }while(0)   /* PG口时钟使能 */



// 使用宏拼接生成完整命令
#define AT_CMD_JOIN_AP(cmd, ssid, pass)  cmd "=\""ssid"\",\""pass"\""

// 使用宏拼接生成完整命令
#define MQTT_USER_CONFIG(cmd, user, pass , cid)  cmd "=0,1,\""user"\",\""pass"\",\""cid"\",0,0,\"\""

// 使用宏拼接生成完整命令
#define MQTT_CONNECT(cmd, addr, port)  cmd "=0,\"" addr "\"," port ",1"

// 使用宏拼接生成完整命令
#define MQTT_CONN_TOPIC(cmd, topic)  cmd "=0,\""topic"\",0"

extern char USART2_RX_BUF[USART2_RX_BUF_SIZE];
extern char Usart2_TxBuff[USART2_TXBUFF_SIZE];


/* MQTT协议封装部分 */
extern const uint8_t parket_connetAck[];
extern const uint8_t parket_disconnet[];
extern const uint8_t parket_heart[];
extern const uint8_t parket_heart_reply[];
extern const uint8_t parket_subAck[];
extern const uint8_t packet_content[];
	
void USART2_sendonechar(uint8_t data);
void USART2_sendstring(uint8_t *data,uint16_t length);

#define BYTE0(dwTemp)       (*( char *)(&dwTemp))
#define BYTE1(dwTemp)       (*((char *)(&dwTemp) + 1))
#define BYTE2(dwTemp)       (*((char *)(&dwTemp) + 2))
#define BYTE3(dwTemp)       (*((char *)(&dwTemp) + 3))




/* 声明uart2串口输出函数 */
void uart2_printf(char*,...);

/* 声明uart2串口输出函数 */
uint8_t WiFi_init(void);

/* 定义uart2发送数据是否成功判断方法 */
char WiFi_SendCmd(char *cmd, int timeout);

/* 定义WiFi复位方法 */
char WiFi_Reset(int timeout);

/* 定义WiFi发送方法 */
char WiFi_Send(char *sendbuf);

/* 定义链接服务器方法 */
char WiFi_Connect_Server(int timeout);

/* MQTT发送数据 */
void MQTT_SendBuf(uint8_t *buf,uint16_t len);

/* MQTT连接服务器的打包函数 */
uint8_t MQTT_Connect(char *ClientID,char *Username,char *Password);

/* MQTT订阅/取消订阅数据打包函数 */
uint8_t MQTT_SubscribeTopic(char *topic,uint8_t qos,uint8_t whether);

/* MQTT发布数据打包函数 */
uint8_t MQTT_PublishData(char *message, uint8_t qos);
#endif
