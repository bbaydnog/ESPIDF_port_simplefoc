# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## 项目概述

ESP32S3 开发板基于 ESP-IDF v5.2.2 移植 SimpleFOC 库，用于 BLDC 电机控制。本项目为 C++ 项目。

## 常用命令

```bash
# 构建项目
idf.py build

# 烧录固件
idf.py -p PORT flash

# 监控串口输出
idf.py -p PORT monitor

# 清理构建
idf.py fullclean

# 设置目标芯片
idf.py set-target esp32s3
```

## 架构说明

- `main/main.cpp` - 主程序入口，包含电机控制逻辑
- `managed_components/` - 依赖的 ESP-IDF 组件（esp_simplefoc、arduino-foc、iqmath、i2c_bus）
- 主要依赖：`espressif/esp_simplefoc ^1.2.3`

## 关键类

- `BLDCMotor` - BLDC 电机控制类
- `BLDCDriver3PWM` - 3路 PWM 驱动类
- `SimpleFOCDebug` - 调试输出控制

## 开发注意事项

- 使用 `idf_component.yml` 管理依赖
- 组件注册在 `main/CMakeLists.txt` 中完成
