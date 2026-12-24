/*  报警管理工具  */
import thresholdManager from './thresholdManager';
import { mqtt_publish } from './mqtt_util';
import config from '../page_config/config.js';

export default {
  alarmCoolingEndTimes: {},
  COOLING_DURATION: 60000,
  
  checkAndAlarm(data) {
    // 保持原有逻辑不变...
    const pages = getCurrentPages();
    const currentPage = pages[pages.length - 1];
    if (currentPage.route === 'pages/login/login') {
      return;
    }
    
    const allCurrentAlarms = [];
    Object.keys(data).forEach(deviceKey => {
      const value = data[deviceKey];
      const alarmInfo = thresholdManager.checkThreshold(deviceKey, value);
      if (alarmInfo) {
        allCurrentAlarms.push(alarmInfo);
      }
    });
    
    if (allCurrentAlarms.length === 0) {
      return;
    }
    
    const now = Date.now();
    const newAlarms = allCurrentAlarms.filter(alarm => {
      const { deviceKey } = alarm;
      return !this.alarmCoolingEndTimes[deviceKey] || now > this.alarmCoolingEndTimes[deviceKey];
    });
    
    if (newAlarms.length === 0) {
      console.log('所有超标设备均在冷却期内，不重复发送报警');
      return;
    }
    
    newAlarms.forEach(alarm => {
      this.alarmCoolingEndTimes[alarm.deviceKey] = now + this.COOLING_DURATION;
    });
    
    this.sendSummaryAlarmMessage(allCurrentAlarms);
    this.showSummaryAlarmDialog(allCurrentAlarms);
  },
  
  /**
   * 发送汇总报警消息（仅保留每个设备的message字段）
   * @param {Array} allAlarms - 所有当前超标的设备信息
   */
  sendSummaryAlarmMessage(allAlarms) {
    const summaryMessage = {
      timestamp: Date.now(),
      total: allAlarms.length,
      devices: allAlarms.map(alarm => {
        const { deviceKey, type } = alarm;
        const device = config.devices.find(d => d.key === deviceKey);
        // 仅返回包含message的对象，去掉其他字段
        return {
          message: type === 'over' ? device?.alarmMessage?.over : device?.alarmMessage?.under
        };
      })
    };
    
    mqtt_publish(summaryMessage);
    console.log(`已发送汇总报警（共${allAlarms.length}个设备）:`, summaryMessage);
  },
  
  // 弹窗逻辑保持不变（如需简化弹窗内容可同步调整，此处不影响MQTT消息）
  showSummaryAlarmDialog(allAlarms) {
    let content = '以下设备超出阈值：\n';
    allAlarms.forEach(alarm => {
      const { type, deviceKey, value, threshold } = alarm;
      const device = config.devices.find(d => d.key === deviceKey);
      const symbol = type === 'over' ? '↑' : '↓';
      const direction = type === 'over' ? '超过' : '低于';
      content += `\n${device?.label || deviceKey} ${symbol}
当前值: ${value} | 阈值: ${threshold}
(${direction} ${Math.abs(value - threshold)})`;
    });
    content += '\n\n已自动发送汇总报警信息';
    
    uni.showModal({
      title: `批量报警提示（共${allAlarms.length}个）`,
      content,
      showCancel: false,
      confirmText: '关闭'
    });
  }
};