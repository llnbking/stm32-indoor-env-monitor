<template>
  <view class="wrap">
    <!-- 主监控卡片：OLED显示屏风格（现代化卡片版） -->
    <view class="monitor-card">
      <view class="card-header">
        <text class="header-icon">🖥</text>
        <text class="header-title">OLED 显示屏</text>
      </view>

      <view class="card-body">
        <!-- 数据显示区域 -->
        <view class="data-section">
          <view class="data-item-card" v-for="(item, index) in dataItems" :key="'data-'+index">
            <view class="data-content">
              <text class="data-label">{{ item.label }}</text>
              <text class="data-value">{{ item.value }}</text>
            </view>

            <!-- 带阈值的进度条 -->
            <view v-if="hasThresholdConfig(item)" class="progress-wrapper">
              <view class="progress-bar">
                <view 
                  class="progress-fill"
                  :style="{ width: getDataProgress(item) + '%' }"
                  :class="getProgressStatusClass(item)"
                ></view>
              </view>
            </view>
          </view>

          <!-- 单片机状态 -->
          <view class="data-item-card status-card">
            <text class="data-label">单片机状态</text>
            <text class="data-value" :class="{ 'online': Stm32Status, 'offline': !Stm32Status }">
              {{ Stm32Status ? '在线' : '离线' }}
            </text>
          </view>
        </view>

        <!-- 分隔线 -->
        <view class="section-divider"></view>

        <!-- 控制区域 -->
        <view class="control-section">
          <view class="control-item-card" v-for="(item, index) in ctrlItems" :key="'ctrl-'+index">
            <view class="control-info">
              <text class="control-label">{{ item.label }}</text>
              <view class="status-dot" :class="{ 'active': getCtrlItemStatus(item) }"></view>
            </view>
            <!-- 修复核心：添加自闭合 / 解决标签未结束错误 -->
            <switch
              :checked="item.value"
              @change="(e) => toggleSwitch(item)"
              class="control-switch"
              color="#00ff88"
            />
          </view>
        </view>
      </view>
    </view>

    <!-- 底部 TabBar 占位 -->
    <view class="tabbar-placeholder"></view>
  </view>
</template>

<script setup>
// 脚本部分：对齐参考代码，确保MQTT日志正常输出
import { ref, onMounted, onUnmounted } from 'vue';
import { mqttClient, connectStatus, mqtt_connect, mqtt_disconnect, mqtt_publish, Stm32Status } from '../../utils/mqtt_util.js';
import config from '../../page_config/config.js';
import historyManager from '../../utils/historyManager.js';
import alarmManager from '../../utils/alarmManager.js';

// 设备数据
const dataItems = ref(config.devices);
const ctrlItems = ref(config.devices_ctrl);
const latestMqttData = ref({}); // 存储最新MQTT接收数据

// 页面挂载连接MQTT并监听消息
onMounted(() => {
  mqtt_connect().then(() => {
    console.log('MQTT连接成功，开始监听消息');
    // 监听MQTT消息并第一时间打印日志
    mqttClient.value.on('message', (topic, message) => {
      // console.log('页面收到MQTT消息:', {
      //   主题: topic,
      //   原始消息: message.toString(),
      //   接收时间: new Date().toLocaleString()
      // });
      handleMqttMessage(message.toString());
    });
  }).catch(err => {
    console.error('MQTT连接失败:', err);
  });
});

/**
 * 处理MQTT接收的消息
 * @param {string} message - MQTT消息字符串
 */
function handleMqttMessage(message) {
  try {
    const data = JSON.parse(message);
    latestMqttData.value = data;

    // 更新数值监控设备
    dataItems.value.forEach(item => {
      if (data.hasOwnProperty(item.key)) {
        item.value = data[item.key] + (item.unit || '');
      }
    });

    // 更新控制设备状态
    ctrlItems.value.forEach(item => {
      if (data.hasOwnProperty(item.key)) {
        item.value = Boolean(data[item.key]);
      }
    });

    // 保存历史数据+告警检查
    historyManager.saveHistoryData(data);
    alarmManager.checkAndAlarm(data);
   console.log('MQTT消息解析成功:', JSON.stringify(data));
  } catch (e) {
    console.error('解析MQTT消息失败:', {
      原始消息: message,
      错误信息: e.message
    });
  }
}

/**
 * 获取控制设备的真实状态（供指示灯使用）
 */
function getCtrlItemStatus(item) {
  if (!Stm32Status.value) return false;
  if (latestMqttData.value.hasOwnProperty(item.key)) {
    return Boolean(latestMqttData.value[item.key]);
  }
  return false;
}

/**
 * 切换开关状态并发送MQTT消息
 */
function toggleSwitch(item) {
  if (!connectStatus.value) {
    uni.showToast({ title: 'MQTT未连接', icon: 'none' });
    console.warn('MQTT未连接，无法发送消息');
    return;
  }

  // 本地切换状态
  const newStatus = !item.value;
  item.value = newStatus;

  // 发送MQTT消息
  if (item.mqttConfig) {
    const sendMessage = newStatus ? item.mqttConfig.onMessage : item.mqttConfig.offMessage;
    console.log(`发送MQTT消息: ${sendMessage}`);
    mqtt_publish({ message: sendMessage });
  } else {
    console.warn(`控件${item.label}无MQTT配置，无法发送消息`);
  }
}

/**
 * 判断是否有阈值配置
 */
function hasThresholdConfig(item) {
  return item.thresholdMin !== undefined && item.thresholdMax !== undefined;
}

/**
 * 计算进度条百分比
 */
function getDataProgress(item) {
  const currentValue = parseFloat(item.value.toString().replace(/[^\d.]/g, '')) || 0;
  const min = item.thresholdMin || 0;
  const max = item.thresholdMax || 100;
  if (max <= min) return 0;
  const progress = ((currentValue - min) / (max - min)) * 100;
  return Math.max(0, Math.min(100, progress));
}

/**
 * 获取进度条状态类名
 */
function getProgressStatusClass(item) {
  const currentValue = parseFloat(item.value.toString().replace(/[^\d.]/g, '')) || 0;
  const min = item.thresholdMin || 0;
  const max = item.thresholdMax || 100;

  if (currentValue < min) return 'progress-low';
  if (currentValue > max) return 'progress-high';
  return 'progress-normal';
}

// 页面卸载断开MQTT连接
onUnmounted(() => {
  console.log('页面卸载，断开MQTT连接');
  mqtt_disconnect();
});
</script>

<style lang="scss" scoped>
page {
  background: linear-gradient(135deg, #f5f8ff 0%, #eef2ff 100%);
}

.wrap {
  padding: 32rpx;
  min-height: 100vh;
  box-sizing: border-box;
}

.monitor-card {
  background: #ffffff;
  border-radius: 28rpx;
  overflow: hidden;
  box-shadow: 0 12rpx 40rpx rgba(100, 120, 160, 0.08);
  margin-bottom: 40rpx;
}

.card-header {
  display: flex;
  align-items: center;
  padding: 32rpx 40rpx;
  background: linear-gradient(120deg, #667eea 0%, #764ba2 100%);
  color: #ffffff;
}

.header-icon {
  font-size: 48rpx;
  margin-right: 20rpx;
}

.header-title {
  font-size: 40rpx;
  font-weight: 700;
}

.card-body {
  padding: 40rpx;
}

/* 数据项卡片 */
.data-section {
  margin-bottom: 40rpx;
}

.data-item-card {
  background: #f8fbff;
  border-radius: 20rpx;
  padding: 28rpx 32rpx;
  margin-bottom: 24rpx;
  display: flex;
  flex-direction: column;
  gap: 16rpx;
  box-shadow: 0 6rpx 20rpx rgba(0, 0, 0, 0.03);
  transition: transform 0.2s ease;
}

.data-item-card:active {
  transform: translateY(2rpx);
}

.data-content {
  display: flex;
  justify-content: space-between;
  align-items: center;
}

.data-label {
  font-size: 32rpx;
  color: #3a4a5c;
  font-weight: 600;
}

.data-value {
  font-size: 36rpx;
  font-weight: 700;
  color: #1e293b;
}

.data-value.online {
  color: #16a34a;
}

.data-value.offline {
  color: #dc2626;
}

/* 进度条 */
.progress-wrapper {
  width: 100%;
}

.progress-bar {
  width: 100%;
  height: 12rpx;
  background: #e2e8f0;
  border-radius: 12rpx;
  overflow: hidden;
}

.progress-fill {
  height: 100%;
  border-radius: 12rpx;
  transition: all 0.4s ease;
}

.progress-normal { background: linear-gradient(90deg, #4ade80, #22c55e); }
.progress-low    { background: linear-gradient(90deg, #60a5fa, #3b82f6); }
.progress-high   { background: linear-gradient(90deg, #f87171, #ef4444); }

/* 分隔线 */
.section-divider {
  height: 2rpx;
  background: linear-gradient(90deg, transparent, #e2e8f0, transparent);
  margin: 40rpx 0;
}

/* 控制项 */
.control-section {}

.control-item-card {
  display: flex;
  align-items: center;
  justify-content: space-between;
  background: #f8fbff;
  padding: 28rpx 32rpx;
  border-radius: 20rpx;
  margin-bottom: 24rpx;
  box-shadow: 0 6rpx 20rpx rgba(0, 0, 0, 0.03);
}

.control-info {
  display: flex;
  align-items: center;
  gap: 20rpx;
}

.control-label {
  font-size: 32rpx;
  color: #3a4a5c;
  font-weight: 600;
}

.status-dot {
  width: 20rpx;
  height: 20rpx;
  border-radius: 50%;
  background: #cbd5e1;
  transition: all 0.3s ease;
}

.status-dot.active {
  background: #22c55e;
  box-shadow: 0 0 20rpx rgba(34, 197, 94, 0.4);
}

.control-switch {
  transform: scale(1.1);
}

/* 底部占位 */
.tabbar-placeholder {
  height: 140rpx;
}
</style>