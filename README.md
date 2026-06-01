# port_simplefoc_example

ESP32S3 开发板基于 ESP-IDF v5.2.2 移植 SimpleFOC 库进行电机控制

## 项目简介

本项目使用 ESP32S3 开发板，通过 SimpleFOC 库实现 BLDC 电机的闭环速度控制（带AS5600编码器反馈）。

## 硬件要求

- ESP32S3 开发板
- BLDC 电机（14极对数）
- 电机驱动板（3相PWM驱动）
- AS5600 磁性编码器

## 引脚分配

### 电机PWM引脚
| 功能 | GPIO引脚 |
|------|----------|
| PWM通道A | GPIO4 |
| PWM通道B | GPIO5 |
| PWM通道C | GPIO6 |
| 使能引脚 | GPIO10 |

### 编码器I2C引脚（AS5600）
| 功能 | GPIO引脚 |
|------|----------|
| SCL | GPIO17 |
| SDA | GPIO18 |
| VDD | 3.3V |
| GND | GND |

## 开发环境配置

### 1. 安装 ESP-IDF v5.2.2

按照乐鑫官方文档安装 ESP-IDF 开发环境：
https://docs.espressif.com/projects/esp-idf/zh_CN/latest/esp32s3/get-started/

### 2. 设置目标芯片

```bash
idf.py set-target esp32s3
```

### 3. 构建项目

```bash
idf.py build
```

### 4. 烧录固件

```bash
idf.py -p COM端口号 flash
```

### 5. 监控串口输出

```bash
idf.py -p COM端口号 monitor
```

## 代码结构

- `main/main.cpp` - 主程序，包含电机控制逻辑
- `managed_components/` - 依赖的ESP-IDF组件
  - `espressif__esp_simplefoc` - SimpleFOC库的ESP32移植版本
  - `espressif__arduino-foc` - Arduino FOC核心库
  - `espressif__iqmath` - 定点数学库

## 主要功能

当前代码实现：
- AS5600编码器初始化（I2C通信，GPIO17/18）
- BLDC电机初始化（14极对数）
- 3路PWM输出驱动
- 闭环速度控制模式
- 以1.2 rad/s的目标速度持续旋转（带编码器反馈）
