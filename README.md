# 基于 STM32 的室内环境监测与远程控制系统

STM32F103C8T6 + FreeRTOS + ESP8266 + MQTT + uni-app 的室内环境监测 Demo。

仓库地址：<https://github.com/llnbking/stm32-indoor-env-monitor>

```bash
git clone https://github.com/llnbking/stm32-indoor-env-monitor.git
```
采集温湿度、酒精、空气质量、粉尘、火焰六类环境量，OLED 本地显示，经 WiFi 以 MQTT 上报；
配套 uni-app 安卓端支持实时查看、历史曲线、阈值配置、远程控制与视频监控，异常时板载声光报警。

## 功能特性

- 六路环境量采集：DHT11 温湿度、MQ3 酒精、MQ135 空气质量、GP2Y1010AU0F 粉尘、火焰传感器
- 本地显示：0.96 英寸 OLED（SSD1306，软件 I²C，四行数据）
- 上报链路：ESP8266-01S AT 指令接入 WiFi，MQTT 报文手写封包（CONNECT / SUBSCRIBE / PUBLISH）
- 远程控制：2 路继电器、2 路电机（TB6612，TIM3 50 Hz PWM）
- 报警：蜂鸣器 + LED，收到 error 指令后触发，10 s 自动解除
- 客户端：uni-app（Vue 3）安卓 App，MQTT over WebSocket，SQLite 存历史数据

## 仓库结构

```
单片机程序/        Keil MDK 工程（CubeMX 生成 + 应用代码）
  Core/            HAL 初始化、FreeRTOS 任务、中断
  Drivers/         STM32F1 HAL 与 CMSIS
  Drivers_User/    外设驱动：DHT11 / ESP8266 MQTT / OLED / PM2.5 / key / tb6612
  Middlewares/     FreeRTOS 10 源码
原理图/            立创EDA 原理图 PDF、PCB 与原理图源文件（JSON）
APP程序/           uni-app 安卓客户端源码
```

## 硬件引脚

| 功能 | 引脚 | 说明 |
|---|---|---|
| 火焰 AO | PA0 | ADC_IN0 |
| MQ3 AO | PA1 | ADC_IN1 |
| MQ135 AO | PA4 | ADC_IN4 |
| 粉尘 VO | PA5 | ADC_IN5 |
| 粉尘 LED 触发 | PC14 | 低电平点亮 |
| DHT11 DQ | PB14 | 单总线，4.7 k 上拉 |
| OLED SCL / SDA | PB8 / PB9 | 软件 I²C |
| ESP8266 TX / RX | PA2 / PA3 | USART2，115200 + DMA |
| ESP8266 RST | PA15 | 硬复位 |
| 电机 PWMA / PWMB | PB0 / PB1 | TIM3_CH3 / TIM3_CH4，50 Hz |
| 继电器 1 / 2 | PB12 / PC15 | 低电平吸合 |
| 蜂鸣器 / LED | PA8 / PB15 | 低电平有效 |
| 调试串口 | PA9 / PA10 | USART1，9600 |
| SWD | PA13 / PA14 | 烧录调试 |

## 使用前必须修改的配置

`单片机程序/Drivers_User/ESP8266_01S.h`：

```c
#define WIFI_SSID        "YOUR_WIFI_SSID"
#define WIFI_PASS        "YOUR_WIFI_PASSWORD"
#define MQTT_USER_NAME   "YOUR_MQTT_USER"
#define MQTT_USER_PASS   "YOUR_MQTT_PASSWORD"
#define SERVER_IP_ADDRESS "YOUR_SERVER_IP"    // 端口 1883
```

`APP程序/.../page_config/config.js`：把 `url` 改成自己的 MQTT WebSocket 地址（如 `192.168.1.10:8083`），并根据实际账号填写 `username` / `password`。

## MQTT 协议约定

- 上报主题：`htbbdd`（设备 → App），QoS 0，每秒一帧 JSON：

```json
{"code":"htbbdd","temp":26,"humi":55,"fire":0,"MQ3":820,"MQ135":1450,"fc":310}
```

- 控制主题：`htbbdd_ctrl`（App → 设备），文本指令：

| 指令 | 作用 |
|---|---|
| `jdq:1` / `jdq:0` | 继电器 1 吸合 / 断开 |
| `jdq2:1` / `jdq2:0` | 继电器 2 吸合 / 断开 |
| `moto1:1` / `moto1:0` | 电机 1 启动 / 停止 |
| `moto2:1` / `moto2:0` | 电机 2 启动 / 停止 |
| `error` | 触发声光报警（10 s 后自动解除） |

## 编译与烧录

### 固件
1. Keil MDK 5 打开 `单片机程序/MDK-ARM/FreeRTOS_Demo.uvprojx`
2. 按上表修改 WiFi / MQTT 配置后编译
3. ST-Link 接 SWDIO(PA13)、SWCLK(PA14)、GND、3.3V，Keil 中 Download 即可
4. 备选串口 ISP：BOOT0 拉高复位，USB-TTL 接 PA9 / PA10，用 FlyMcu 或 STM32CubeProgrammer 烧 hex

配置文件 `单片机程序/FreeRTOS_Demo.ioc` 可用 STM32CubeMX 打开查看时钟与外设配置（重新生成会覆盖用户代码，谨慎操作）。

### 客户端
1. HBuilderX 导入 `APP程序/基于单片机的室内环境监测系统设计-app`
2. 在项目目录执行 `npm install` 安装依赖
3. 修改 `page_config/config.js` 中的 MQTT 地址
4. 运行到手机或云打包 APK

## 已知问题

- 固件默认 `configUSE_PREEMPTION = 0`（协作式调度），延时仍为忙等，联网初始化时会阻塞其他任务；自己用时建议改为抢占式并让延时接入 `vTaskDelay`
- TB6612 方向脚（AIN1/AIN2/BIN1/BIN2/STBY）未在固件中驱动，接实际硬件时需补充
- 串口接收为 DMA 普通模式，收满 200 字节后需重置；MQTT 指令解析按固定偏移 `+5`
- 传感器 5V 供电时模拟输出需分压后再接 3.3V ADC 引脚

## 注意

- 原理图、PCB、App 仅用于学习交流，接入实际 220 V 强电前请做好隔离与安全测试
