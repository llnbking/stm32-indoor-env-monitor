export default {
	index_config:{
		show_control_btn:false // 显示主页 手/自动控制按钮
	},
	
	// MQTT连接配置
	mqtt: {
		url: 'YOUR_SERVER_IP:8083',
		topic: 'htbbdd', // 接收数据的主题
		topic_ctrl: 'htbbdd_ctrl', // 发送控制指令的主题
		qos: 0, // QoS等级（0/1/2）
		clientId: 'uniapp-client-' + Math.random().toString(36).substring(2, 10), // 随机客户端ID
		username: 'your-username', // 用户名
		password: 'your-password', // 密码
		keepalive: 60, // 60秒心跳
		clean: true, // 断开连接后清除会话
		reconnectPeriod: 3000, // 3秒后自动重连
		connectTimeout: 10000, // 10秒连接超时
		stm32_Olnine_time:3000 // 此处在判定单片机多久未发送mqtt视为离线状态 单位毫秒
	},

	// 按钮设备数据组，用来添加按钮card的 这个数组不会在历史数据以及阈值设置中循环出来
	devices_ctrl: [
{
	label: '排风',
	icon: '/static/logo.png',
	key: 'LIGHT1',
	type: 'switch', // 开关类型
	value: false, // 初始状态
	// MQTT配置
	mqttConfig: {
		onMessage: 'moto1:1', // 开启时发送的消息
		offMessage: 'moto1:0' // 关闭时发送的消息
	}
},



{
	label: '加湿器',
	icon: '/static/logo.png',
	key: 'LIGHT3',
	type: 'switch', // 开关类型
	value: false, // 初始状态
	// MQTT配置
	mqttConfig: {
		onMessage: 'jdq:1', // 开启时发送的消息
		offMessage: 'jdq:0' // 关闭时发送的消息
	}
},
		
	{
		label: '空调',
		icon: '/static/logo.png',
		key: 'LIGHT3',
		type: 'switch', // 开关类型
		value: false, // 初始状态
		// MQTT配置
		mqttConfig: {
			onMessage: 'jdq2:1', // 开启时发送的消息
			offMessage: 'jdq2:0' // 关闭时发送的消息
		}
	},	

		// 可以添加更多按钮的数据项 
	],

	// 设备数据数组：icon字段改为static文件夹中图片的路径  这里面的标签卡会在历史数据和阈值设置中循环出来
	devices: [
		
		{
			label: '空气温度',
			icon: '/static/logo.png',
			value: '--',
			key: 'temp',
			unit:'%',
			thresholdMax: 10000, // 默认最大阈值 
			thresholdMin: -100, // 默认最小阈值
			alarmMessage: { // 报警时发送的消息
				over: 'errorjdq2:1',
				under: 'errorjdq2:1'
			}
		}
		
		,{
			label: '空气湿度',
			icon: '/static/logo.png',
			value: '--',
			key: 'humi',
			unit:'%',
			thresholdMax: 10000, // 默认最大阈值 
			thresholdMin: -100, // 默认最小阈值
			alarmMessage: {
				over: 'errorjdq2:1',
				under: 'errorjdq2:1jdq:1'
			}
		}
		
		,{
			label: '火焰',
			icon: '/static/logo.png',
			value: '--',
			key: 'fire',
			unit:'',
			thresholdMax: 10000, // 默认最大阈值 
			thresholdMin: -100, // 默认最小阈值
			alarmMessage: {
				over: 'error',
				under: 'error'
			}
		}
		
		,{
			label: '甲醛',
			icon: '/static/logo.png',
			value: '--',
			key: 'MQ3',
			unit:'',
			thresholdMax: 10000, // 默认最大阈值 
			thresholdMin: -100, // 默认最小阈值
			alarmMessage: { // 报警时发送的消息
				over: 'errormoto1:1',
				under: 'errormoto2:1'
			}
		}
		
		,{
			label: '有害气体',
			icon: '/static/logo.png',
			value: '--',
			key: 'MQ135',
			unit:'',
			thresholdMax: 10000, // 默认最大阈值 
			thresholdMin: -100, // 默认最小阈值
			alarmMessage: { // 报警时发送的消息
				over: 'errormoto1:1',
				under: 'errormoto1:1'
			}
		}
		
	,{
			label: 'PM2.5',
			icon: '/static/logo.png',
			value: '--',
			key: 'fc',
			unit:'',
			thresholdMax: 10000, // 默认最大阈值 
			thresholdMin: -100, // 默认最小阈值
			alarmMessage: { // 报警时发送的消息
				over: 'errormoto1:1',
				under: 'errormoto1:1'
			}
		}

		// 可以添加更多设备数据项 
	],
	
	knobItems: [
	 //  {
	 //    icon: '/static/monkey.png', // 旋钮上面的图标
	 //    label: '音量调节',          // 显示名称
	 //    value: 0,                  // 初始值
	 //    range: [0, 100, 1],         // [最小值, 最大值, 步长]
	 //    unit: '%',                  // 单位
	 //    angleRange: [0, 360],       // 旋转角度范围（0-360度）
	 //    theme: {
	 //      base: '/static/cycle_btn_bkp.png',  // 旋钮底座图标
	 //      handle: '/static/btn_pic.png' // 旋钮手柄图标
	 //    },
		// // MQTT配置
		// mqttConfig: {
		// 	Message: 'ff', // 旋转时发送的key，旋转发送的值为旋转的值
		// }
	 //  },
	 //  {
	 //    icon: '/static/monkey.png',
	 //    label: '亮度调节',
	 //    value: 0,
	 //    range: [0, 100, 1],
	 //    unit: '%',
	 //    angleRange: [0, 360],
	 //    theme: {
	 //      base: '/static/cycle_btn_bkp.png',
	 //      handle: '/static/btn_pic.png'
	 //    },
		// // MQTT配置
		// mqttConfig: {
		// 	Message: 'ss', 
		// }
	 //  }
	]
}