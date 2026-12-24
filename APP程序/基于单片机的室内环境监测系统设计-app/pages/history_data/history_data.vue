<template>
  <view class="history-page">
    <!-- 顶部粘性选择卡片 -->
    <view class="selector-card">
      <view class="selector-title">选择监测设备</view>
      <picker 
        @change="onFieldChange" 
        :value="selectedFieldIndex" 
        :range="fieldLabels"
        class="device-picker"
      >
        <view class="picker-display">
          <text class="selected-label">
            {{ fieldLabels[selectedFieldIndex] || '请选择设备' }}
          </text>
          <text class="picker-arrow">▼</text>
        </view>
      </picker>
    </view>

    <!-- 数据列表 -->
    <view class="history-list" v-if="historyData.length > 0">
      <view class="list-item-card" v-for="(item, index) in historyData" :key="index">
        <view class="item-header">
          <text class="item-time">{{ item.datetime }}</text>
          <text class="item-key">{{ item.key }}</text>
        </view>
        <view class="item-value">{{ item.value }}</view>
      </view>
    </view>

    <!-- 空状态提示 -->
    <view class="empty-state" v-if="historyData.length === 0 && hasQueried">
      <view class="empty-icon">📊</view>
      <view class="empty-text">
        {{ !selectedField ? '请先选择一个设备进行查询' : '暂无该设备的历史记录' }}
      </view>
    </view>
  </view>
</template>

<script setup>
import { ref, computed, onMounted } from 'vue';
import config from '../../page_config/config.js';
import historyManager from '../../utils/historyManager.js';

const devices = computed(() => {
  return Array.isArray(config.devices) ? config.devices : [];
});

const fieldLabels = computed(() => {
  return ['请选择设备', ...devices.value.map(device => device.label || '未知字段')];
});

const fieldKeys = computed(() => {
  return [null, ...devices.value.map(device => device.key || '')];
});

const selectedFieldIndex = ref(0);

const selectedField = computed(() => {
  if (selectedFieldIndex.value <= 0 || selectedFieldIndex.value >= fieldKeys.value.length) {
    return null;
  }
  return fieldKeys.value[selectedFieldIndex.value];
});

const historyData = ref([]);
const hasQueried = ref(false);

// 默认加载第一个设备（如果有）
onMounted(() => {
  if (devices.value.length > 0) {
    selectedFieldIndex.value = 1; // 默认选中第一个设备
    queryHistory();
  }
});

const onFieldChange = (e) => {
  selectedFieldIndex.value = e.detail.value;
  queryHistory();
};

const queryHistory = () => {
  if (!selectedField.value) {
    historyData.value = [];
    hasQueried.value = true;
    return;
  }

  try {
    const results = historyManager.queryHistoryData({
      field: selectedField.value,
      startTime: null,
      endTime: null
    });

    historyData.value = results.map(record => ({
      datetime: record.datetime || new Date(record.timestamp).toLocaleString('zh-CN', {
        year: 'numeric',
        month: '2-digit',
        day: '2-digit',
        hour: '2-digit',
        minute: '2-digit',
        second: '2-digit'
      }).replace(/\//g, '-'),
      value: record[selectedField.value] ?? '—',
      key: selectedField.value
    })).sort((a, b) => new Date(b.datetime) - new Date(a.datetime));

    hasQueried.value = true;
  } catch (err) {
    console.error('查询历史数据失败:', err);
    uni.showToast({ title: '查询失败', icon: 'none' });
    historyData.value = [];
    hasQueried.value = true;
  }
};
</script>

<style lang="scss" scoped>
page {
  background: linear-gradient(135deg, #f5f8ff 0%, #eef2ff 100%);
}

.history-page {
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

/* 数据列表 */
.history-list {
  display: flex;
  flex-direction: column;
  gap: 24rpx;
}

.list-item-card {
  background: #ffffff;
  border-radius: 24rpx;
  padding: 36rpx;
  box-shadow: 0 8rpx 28rpx rgba(15, 40, 80, 0.06);
  border: 1px solid #e2e8f0;
  transition: all 0.2s ease;
}

.list-item-card:active {
  transform: translateY(2rpx);
  box-shadow: 0 6rpx 20rpx rgba(15, 40, 80, 0.08);
}

.item-header {
  display: flex;
  justify-content: space-between;
  align-items: center;
  margin-bottom: 16rpx;
}

.item-time {
  font-size: 28rpx;
  color: #64748b;
}

.item-key {
  font-size: 26rpx;
  color: #3b82f6;
  background: #eff6ff;
  padding: 8rpx 20rpx;
  border-radius: 12rpx;
  font-weight: 500;
}

.item-value {
  font-size: 48rpx;
  font-weight: 700;
  color: #1e293b;
  text-align: center;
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