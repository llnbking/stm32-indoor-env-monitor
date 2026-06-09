# 室内环境监测系统

基于 UniApp 框架开发的室内环境监测移动应用，通过 MQTT 协议与单片机设备通信，实现实时环境数据监测和设备控制。

## 功能特性

- 📱 设备监控 - 实时显示温湿度等环境参数
- 📊 数据可视化 - 饼状图、折线图、柱状图展示
- 🔔 阈值告警 - 自定义告警阈值设置
- 📁 历史数据 - 查看历史记录
- 🔧 设备控制 - 远程控制设备开关

## 技术栈

- UniApp (Vue 3)
- MQTT 协议
- SQLite 数据库
- ECharts 图表

## 开发环境

1. 安装 HBuilderX
2. 导入项目
3. 安装依赖：`npm install`

## 项目结构

```
├── pages/           # 页面目录
├── static/          # 静态资源
├── utils/           # 工具函数
├── uni_modules/     # 第三方组件
├── App.vue          # 应用入口
├── main.js          # 主入口文件
├── pages.json       # 页面配置
└── manifest.json    # 应用配置
```

## License

MIT