// utils/thresholdManager.js
/*  阈值管理工具  */
import config from '../page_config/config.js';

export default {
  STORAGE_KEY: 'deviceThresholds',
  
  /**
    * 初始化阈值（如果本地没有则使用配置中的默认值）
    */
   initThresholds() {
     const saved = this.getThresholds();
     if (!saved || Object.keys(saved).length === 0) {
       const defaultThresholds = {};
       config.devices.forEach(device => {
         // 确保转换为数字类型
         defaultThresholds[device.key] = {
           max: Number(device.thresholdMax) || 0,
           min: Number(device.thresholdMin) || 0
         };
       });
       this.saveThresholds(defaultThresholds);
       return defaultThresholds;
     }
     return saved;
   },
   
   /**
    * 保存阈值到本地存储
    * @param {Object} thresholds - 阈值对象
    */
   saveThresholds(thresholds) {
     try {
       // 确保所有阈值都是数字类型
       const sanitizedThresholds = {};
       for (const key in thresholds) {
         if (thresholds.hasOwnProperty(key)) {
           sanitizedThresholds[key] = {
             max: Number(thresholds[key].max) || 0,
             min: Number(thresholds[key].min) || 0
           };
         }
       }
       
       uni.setStorageSync(this.STORAGE_KEY, sanitizedThresholds);
       return true;
     } catch (error) {
       console.error('保存阈值失败:', error);
       return false;
     }
   },
  
  
  /**
   * 从本地存储获取阈值
   * @returns {Object} 阈值对象
   */
  getThresholds() {
    try {
      return uni.getStorageSync(this.STORAGE_KEY) || {};
    } catch (error) {
      console.error('获取阈值失败:', error);
      return {};
    }
  },
  
  /**
   * 更新特定设备的阈值
   * @param {string} deviceKey - 设备key
   * @param {Object} values - 包含max和min的对象
   */
  updateThreshold(deviceKey, values) {
    const thresholds = this.getThresholds();
    thresholds[deviceKey] = {
      ...thresholds[deviceKey],
      ...values
    };
    return this.saveThresholds(thresholds);
  },
  
  /**
   * 检查值是否超出阈值范围
   * @param {string} deviceKey - 设备key
   * @param {number} value - 要检查的值
   * @returns {Object|null} 超出信息，包含type(over/under)和message
   */
  checkThreshold(deviceKey, value) {
    const thresholds = this.getThresholds();
    const device = config.devices.find(d => d.key === deviceKey);
    const threshold = thresholds[deviceKey];
    
    if (!threshold || !device) return null;
    
    // 转换为数字进行比较
    const numValue = Number(value);
    const max = Number(threshold.max);
    const min = Number(threshold.min);
    
    if (numValue > max) {
      return {
        type: 'over',
        message: device.alarmMessage?.over || `${device.label}超过阈值`,
        deviceKey,
        value: numValue,
        threshold: max
      };
    }
    
    if (numValue < min) {
      return {
        type: 'under',
        message: device.alarmMessage?.under || `${device.label}低于阈值`,
        deviceKey,
        value: numValue,
        threshold: min
      };
    }
    
    return null;
  }
};