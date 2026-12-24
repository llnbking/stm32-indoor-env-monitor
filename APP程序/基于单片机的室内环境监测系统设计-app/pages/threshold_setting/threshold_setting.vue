<template>
  <view class="threshold-page">
    <!-- 设备选择卡片 -->
    <view class="selector-card">
      <view class="selector-title">选择要设置阈值的设备</view>
      <picker 
        @change="onDeviceChange" 
        :value="selectedDeviceIndex" 
        :range="deviceLabels"
        v-if="devices.length > 0"
        class="device-picker"
      >
        <view class="picker-display">
          <text class="selected-label">
            {{ deviceLabels[selectedDeviceIndex] || '请选择设备' }}
          </text>
          <text class="picker-arrow">▼</text>
        </view>
      </picker>
    </view>

    <!-- 阈值设置卡片 -->
    <view class="setting-card" v-if="currentDevice">
      <view class="device-header">
        <image 
          class="device-icon" 
          :src="currentDevice.icon || '/static/default-icon.png'" 
          mode="aspectFit"
        />
        <view class="device-info">
          <text class="device-name">{{ currentDevice.label }}</text>
          <text class="device-key">{{ currentDevice.key }}</text>
        </view>
      </view>

      <view class="threshold-form">
        <view class="input-group">
          <text class="input-label">最小阈值</text>
          <input
            type="digit"
            v-model.number="currentThreshold.min"
            placeholder="请输入最小值"
            class="threshold-input"
          />
        </view>

        <view class="input-group">
          <text class="input-label">最大阈值</text>
          <input
            type="digit"
            v-model.number="currentThreshold.max"
            placeholder="请输入最大值"
            class="threshold-input"
          />
        </view>
      </view>

      <button class="save-button" @click="saveThreshold">
        保存阈值设置
      </button>
    </view>

    <!-- 空状态 -->
    <view class="empty-state" v-if="!currentDevice && devices.length > 0">
      <view class="empty-icon">⚙️</view>
      <view class="empty-text">请先从上方选择一个设备</view>
    </view>

    <view class="empty-state" v-if="devices.length === 0">
      <view class="empty-icon">📋</view>
      <view class="empty-text">暂未配置任何可设置阈值的设备</view>
    </view>
  </view>
</template>

<script setup>
import { ref, computed, watch, onMounted } from 'vue';
import config from '../../page_config/config.js';
import thresholdManager from '../../utils/thresholdManager.js';

const devices = ref([]);
const deviceLabels = computed(() => devices.value.map(d => d.label || '未知设备'));

const selectedDeviceIndex = ref(0);

const currentDevice = computed(() => {
  if (devices.value.length === 0 || selectedDeviceIndex.value < 0) return null;
  return devices.value[selectedDeviceIndex.value];
});

const currentThreshold = ref({ min: 0, max: 100 });

onMounted(async () => {
  try {
    if (Array.isArray(config.devices)) {
      devices.value = config.devices.filter(d => d && d.key);
    }

    thresholdManager.initThresholds();

    if (devices.value.length > 0) {
      selectedDeviceIndex.value = 0;
    }
  } catch (err) {
    console.error('阈值页面初始化失败:', err);
    uni.showToast({ title: '加载失败', icon: 'none' });
  }
});

watch([selectedDeviceIndex, devices], () => {
  if (!currentDevice.value) return;

  const thresholds = thresholdManager.getThresholds();
  const key = currentDevice.value.key;
  const saved = thresholds[key];

  if (saved) {
    currentThreshold.value = { min: Number(saved.min), max: Number(saved.max) };
  } else {
    currentThreshold.value = {
      min: Number(currentDevice.value.thresholdMin) || 0,
      max: Number(currentDevice.value.thresholdMax) || 100
    };
  }
}, { immediate: true });

const onDeviceChange = (e) => {
  selectedDeviceIndex.value = e.detail.value;
};

const saveThreshold = () => {
  if (!currentDevice.value) return;

  try {
    const result = thresholdManager.updateThreshold(currentDevice.value.key, {
      min: Number(currentThreshold.value.min),
      max: Number(currentThreshold.value.max)
    });

    if (result) {
      uni.showToast({ title: '阈值保存成功', icon: 'success' });
    } else {
      throw new Error('保存失败');
    }
  } catch (err) {
    console.error('保存阈值失败:', err);
    uni.showToast({ title: '保存失败', icon: 'none' });
  }
};
</script>

<style lang="scss" scoped>
page {
  background: linear-gradient(135deg, #f5f8ff 0%, #eef2ff 100%);
}

.threshold-page {
  padding: 32rpx;
  min-height: 100vh;
  box-sizing: border-box;
}

/* 选择器卡片 */
.selector-card {
  background: #ffffff;
  border-radius: 28rpx;
  padding: 40rpx;
  margin-bottom: 40rpx;
  box-shadow: 0 12rpx 40rpx rgba(100, 120, 160, 0.08);
  border: 1px solid rgba(100, 140, 255, 0.1);
}

.selector-title {
  font-size: 32rpx;
  color: #64748b;
  margin-bottom: 24rpx;
  font-weight: 500;
}

.device-picker {
  width: 100%;
}

.picker-display {
  display: flex;
  align-items: center;
  justify-content: space-between;
  padding: 32rpx 28rpx;
  background: #f8fbff;
  border-radius: 20rpx;
  border: 2rpx solid #e2e8f0;
  transition: all 0.2s ease;
}

.picker-display:active {
  border-color: #3b82f6;
  background: #eff6ff;
}

.selected-label {
  font-size: 36rpx;
  font-weight: 600;
  color: #1e293b;
}

.picker-arrow {
  font-size: 36rpx;
  color: #94a3b8;
}

/* 设置卡片 */
.setting-card {
  background: #ffffff;
  border-radius: 28rpx;
  padding: 48rpx 40rpx;
  margin-bottom: 60rpx;
  box-shadow: 0 12rpx 40rpx rgba(100, 120, 160, 0.08);
  border: 1px solid #e2e8f0;
}

.device-header {
  display: flex;
  align-items: center;
  margin-bottom: 48rpx;
  padding-bottom: 32rpx;
  border-bottom: 2rpx dashed #e2e8f0;
}

.device-icon {
  width: 120rpx;
  height: 120rpx;
  border-radius: 24rpx;
  background: #f0f7ff;
  padding: 16rpx;
  margin-right: 32rpx;
  box-shadow: 0 8rpx 24rpx rgba(59, 130, 246, 0.15);
}

.device-info {
  flex: 1;
}

.device-name {
  font-size: 44rpx;
  font-weight: 700;
  color: #1e293b;
  display: block;
  margin-bottom: 12rpx;
}

.device-key {
  font-size: 28rpx;
  color: #64748b;
}

/* 输入区域 */
.threshold-form {
  display: flex;
  flex-direction: column;
  gap: 40rpx;
}

.input-group {
  display: flex;
  flex-direction: column;
}

.input-label {
  font-size: 32rpx;
  color: #334155;
  margin-bottom: 16rpx;
  font-weight: 600;
}

.threshold-input {
  height: 100rpx;
  padding: 0 32rpx;
  background: #f8fafc;
  border: 2rpx solid #e2e8f0;
  border-radius: 20rpx;
  font-size: 36rpx;
  color: #0f172a;
  transition: all 0.3s ease;
}

.threshold-input:focus {
  border-color: #3b82f6;
  background: #ffffff;
  box-shadow: 0 0 0 6rpx rgba(59, 130, 246, 0.15);
}

.threshold-input::placeholder {
  color: #94a3b8;
}

/* 保存按钮 */
.save-button {
  width: 100%;
  height: 100rpx;
  border-radius: 50rpx;
  background: linear-gradient(90deg, #3b82f6, #60a5fa);
  color: #ffffff;
  font-size: 36rpx;
  font-weight: 600;
  border: none;
  box-shadow: 0 8rpx 24rpx rgba(59, 130, 246, 0.3);
  transition: all 0.2s ease;
}

.save-button:active {
  transform: scale(0.98);
  box-shadow: 0 4rpx 16rpx rgba(59, 130, 246, 0.4);
}

/* 空状态 */
.empty-state {
  text-align: center;
  padding: 120rpx 40rpx;
  margin-top: 80rpx;
}

.empty-icon {
  font-size: 120rpx;
  margin-bottom: 32rpx;
  opacity: 0.6;
}

.empty-text {
  font-size: 32rpx;
  color: #94a3b8;
  line-height: 1.6;
}
</style>