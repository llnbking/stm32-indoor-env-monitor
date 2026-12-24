<template>
  <view class="login-page">
    <!-- 背景层 -->
    <view class="background"></view>

    <!-- 遮罩层（增强文字可读性） -->
    <view class="overlay"></view>

    <view class="login-container">
      <!-- 标题 -->
      <view class="header">
        <text class="title">{{ isLoginMode ? '欢迎回来' : '创建账号' }}</text>
        <text class="subtitle">{{ isLoginMode ? '登录以继续您的旅程' : '加入我们，开启新体验' }}</text>
      </view>

      <!-- 表单 -->
      <view class="form">
        <view class="input-group">
          <text class="label">用户名</text>
          <input
            class="input"
            placeholder="请输入用户名"
            v-model="username"
          />
        </view>

        <view class="input-group">
          <text class="label">密码</text>
          <input
            class="input"
            type="password"
            placeholder="请输入密码"
            v-model="password"
          />
        </view>

        <view class="input-group" v-if="!isLoginMode">
          <text class="label">确认密码</text>
          <input
            class="input"
            type="password"
            placeholder="请再次输入密码"
            v-model="confirmPassword"
          />
        </view>

        <!-- 提交按钮 -->
        <button
          class="submit-btn"
          @click="handleSubmit"
          :disabled="!isFormValid || isLoading"
          :loading="isLoading"
        >
          {{ isLoginMode ? '登录' : '注册' }}
        </button>

        <!-- 底部链接 -->
        <view class="footer-links">
          <text class="link" @click="toggleMode">
            {{ isLoginMode ? '没有账号？立即注册' : '已有账号？去登录' }}
          </text>
          <text class="link" v-if="isLoginMode" @click="handleForgotPassword">
            忘记密码？
          </text>
        </view>
      </view>
    </view>
  </view>
</template>

<script setup>
import { ref, computed, onMounted } from 'vue';
import DB from '@/utils/sqlite.js';
import '../login/login.scss'; 

// 状态管理
const isLoginMode = ref(true); // true:登录模式 false:注册模式
const username = ref('');
const password = ref('');
const confirmPassword = ref('');
const isLoading = ref(false);
const resetPasswordVisible = ref(false); // 找回密码弹窗控制

// 表单验证
const isFormValid = computed(() => {
  if (!username.value.trim() || !password.value.trim()) {
    return false;
  }
  // 注册模式需要验证密码一致性
  if (!isLoginMode.value && password.value !== confirmPassword.value) {
    return false;
  }
  return true;
});

// 初始化数据库
onMounted(async () => {
  try {
    if (!DB.isOpen()) {
      await DB.openSqlite();
    }
  } catch (e) {
    console.error('数据库初始化失败:', e);
    uni.showToast({
      title: '数据库连接失败',
      icon: 'none'
    });
  }
});

// 切换登录/注册模式
const toggleMode = () => {
  isLoginMode.value = !isLoginMode.value;
  // 清空表单
  password.value = '';
  confirmPassword.value = '';
};

// 处理登录/注册提交
const handleSubmit = async () => {
  if (isLoading.value) return;
  isLoading.value = true;

  try {
    if (isLoginMode.value) {
      await handleLogin();
    } else {
      await handleRegister();
    }
  } catch (e) {
    uni.showToast({
      title: e.message || '操作失败',
      icon: 'none'
    });
  } finally {
    isLoading.value = false;
  }
};

// 登录处理
const handleLogin = async () => {
  const user = await DB.selectTableData('user', 'username', username.value);
  
  if (user.length === 0) {
    throw new Error('用户名不存在');
  }
  
  if (user[0].password !== password.value) {
    throw new Error('密码错误');
  }
  
  // 登录成功
  uni.showToast({
    title: '登录成功',
    icon: 'none'
  });
  
  // 保存登录状态（可选）
  uni.setStorageSync('loginUser', user[0]);
  
  setTimeout(() => {
    uni.switchTab({
      url: '/pages/index/index'
    });
  }, 1000);
};

// 注册处理
const handleRegister = async () => {
  // 检查用户名是否已存在
  const existingUser = await DB.selectTableData('user', 'username', username.value);
  if (existingUser.length > 0) {
    throw new Error('用户名已存在');
  }
  
  // 插入新用户
  const condition = "'username','password'";
  const data = `'${username.value}','${password.value}'`;
  await DB.insertTableData('user', data, condition);
  
  uni.showToast({
    title: '注册成功，请登录',
    icon: 'none'
  });
  
  // 切换到登录模式
  setTimeout(toggleMode, 1000);
};

// 找回密码处理
const handleForgotPassword = async () => {
  if (!username.value.trim()) {
    return uni.showToast({
      title: '请输入用户名',
      icon: 'none'
    });
  }
  
  try {
    const user = await DB.selectTableData('user', 'username', username.value);
    if (user.length === 0) {
      return uni.showToast({
        title: '用户名不存在',
        icon: 'none'
      });
    }
    
    // 这里简化处理，实际应用中可能需要更复杂的验证
    uni.showModal({
      title: '找回密码',
      content: '请输入新密码',
      editable: true,
      placeholderText: '新密码',
      success: async (res) => {
        if (res.confirm && res.content) {
          await DB.updateTableData(
            'user', 
            `password = '${res.content}'`, 
            'username', 
            username.value
          );
          uni.showToast({
            title: '密码已重置',
            icon: 'none'
          });
        }
      }
    });
  } catch (e) {
    uni.showToast({
      title: '操作失败',
      icon: 'none'
    });
  }
};
</script>
<style lang="scss" scoped>
.login-page {
  height: 100vh;
  position: relative;
  display: flex;
  align-items: center;
  justify-content: center;
  overflow: hidden;
}

.background {
  position: absolute;
  inset: 0;
  background: url('https://img.freepik.com/free-vector/wave-gradient-background-luxury-dark-modern-design_343694-3088.jpg') center/cover no-repeat;
  z-index: 1;
}

.overlay {
  position: absolute;
  inset: 0;
  background: linear-gradient(135deg, rgba(15, 25, 50, 0.75), rgba(30, 50, 100, 0.6));
  z-index: 2;
}

.login-container {
  position: relative;
  z-index: 3;
  width: 88%;
  max-width: 720rpx;
  background: rgba(255, 255, 255, 0.15);
  backdrop-filter: blur(20rpx);
  border-radius: 32rpx;
  padding: 80rpx 60rpx;
  box-shadow: 0 20rpx 60rpx rgba(0, 0, 0, 0.3);
}

.header {
  text-align: center;
  margin-bottom: 80rpx;
  .title {
    font-size: 56rpx;
    font-weight: 700;
    color: #ffffff;
  }
  .subtitle {
    display: block;
    margin-top: 20rpx;
    font-size: 30rpx;
    color: rgba(255, 255, 255, 0.85);
  }
}

.form {
  width: 100%;
}

.input-group {
  margin-bottom: 48rpx;
}

.label {
  display: block;
  margin-bottom: 16rpx;
  font-size: 28rpx;
  color: #e0e7ff;
}

.input {
  height: 100rpx;
  padding: 0 32rpx;
  background: rgba(255, 255, 255, 0.2);
  border: 2rpx solid rgba(255, 255, 255, 0.3);
  border-radius: 20rpx;
  font-size: 32rpx;
  color: #ffffff;

  &::placeholder {
    color: rgba(255, 255, 255, 0.6);
  }

  &:focus {
    border-color: #60a5fa;
    background: rgba(255, 255, 255, 0.25);
    box-shadow: 0 0 0 6rpx rgba(96, 165, 250, 0.2);
  }
}

.submit-btn {
  width: 100%;
  height: 100rpx;
  margin: 60rpx 0 40rpx;
  border-radius: 50rpx;
  font-size: 36rpx;
  font-weight: 600;
  background: linear-gradient(90deg, #3b82f6, #60a5fa);
  color: #ffffff;
  border: none;

  &::after {
    border: none;
  }

  &:active {
    transform: scale(0.98);
  }
}

.footer-links {
  display: flex;
  justify-content: space-between;
  font-size: 28rpx;

  .link {
    color: #a5b4fc;

    &:active {
      color: #c7d2fe;
    }
  }
}
</style>