#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <string>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_simplefoc.h"

/**
 * @brief 主程序入口函数
 *
 * 本程序实现BLDC电机的闭环速度控制：
 * 1. 初始化AS5600编码器（I2C通信）
 * 2. 初始化BLDC电机（14极对数）
 * 3. 配置3路PWM输出驱动（GPIO4,5,6）
 * 4. 设置闭环速度控制模式
 * 5. 以固定速度持续旋转电机（带编码器反馈）
 */
extern "C" void app_main(void)
{
    /* ========== 编码器配置 ========== */
    // 创建AS5600编码器对象，配置I2C引脚：
    // I2C_PORT - I2C端口号（ESP32S3的I2C0）
    // GPIO17 - SCL（I2C时钟线）
    // GPIO18 - SDA（I2C数据线）
    AS5600 encoder = AS5600(I2C_NUM_0, GPIO_NUM_17, GPIO_NUM_18);

    /* ========== 电机参数配置 ========== */
    // 创建BLDCMotor对象，参数14表示电机有14个极对数
    BLDCMotor motor = BLDCMotor(14);

    /* ========== 驱动器配置 ========== */
    // 创建3路PWM驱动器，引脚定义：
    // GPIO4 - PWM通道A（电机U相）
    // GPIO5 - PWM通道B（电机V相）
    // GPIO6 - PWM通道C（电机W相）
    // GPIO10 - 使能引脚（高电平使能驱动）
    BLDCDriver3PWM driver = BLDCDriver3PWM(4, 5, 6, 10);

    /* ========== 调试和串口配置 ========== */
    // 启用FOC调试输出，可在串口监视器查看调试信息
    SimpleFOCDebug::enable();
    // 初始化串口，波特率115200，用于调试输出
    Serial.begin(115200);

    /* ========== 电气参数设置 ========== */
    // 电机供电电压（根据实际电源设置，单位：伏特）
    driver.voltage_power_supply = 12;
    // PWM输出电压限制（防止过压损坏电机，单位：伏特）
    driver.voltage_limit = 2;

    /* ========== 驱动器初始化 ========== */
    // 初始化PWM驱动，配置LEDC通道1,2,3（ESP32S3的LED PWM控制器通道）
    driver.init({1, 2, 3});
    // 将驱动器连接到电机对象
    motor.linkDriver(&driver);

    /* ========== 编码器初始化 ========== */
    // 初始化编码器I2C通信
    encoder.init();
    // 将编码器连接到电机对象（用于闭环控制的角度反馈）
    motor.linkSensor(&encoder);

    /* ========== 电机控制参数设置 ========== */
    // 速度限制（单位：rad/s，防止电机过速）
    motor.velocity_limit = 200.0;
    // 电机电压限制（单位：伏特）
    motor.voltage_limit = 12.0;
    // 设置控制模式为闭环速度控制
    // velocity: 需要编码器反馈，闭环速度控制
    // PID参数会在motor.init()中自动配置
    motor.controller = MotionControlType::velocity;

    /* ========== 电机初始化 ========== */
    // 初始化电机，配置FOC算法参数
    // 此函数会自动校准编码器零位
    motor.init();

    /* ========== 主控制循环 ========== */
    // 无限循环，持续控制电机旋转
    while (1)
    {
        // 以1.2 rad/s的目标速度旋转电机
        // 参数为正数表示正转，负数表示反转
        // 闭环控制会根据编码器反馈自动调整PWM输出
        motor.move(1.2f);
        // 延时1个tick（约1ms），让出CPU给其他任务
        vTaskDelay(1 / portTICK_PERIOD_MS);
    }

    // 以下代码在正常情况下不会执行（因为while(1)是无限循环）
    // 只有在任务被删除时才会调用
    encoder.deinit();
    driver.deinit();
}
