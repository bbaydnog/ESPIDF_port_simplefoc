#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <string>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_simplefoc.h"

extern "C" void app_main(void)
{
    BLDCMotor motor = BLDCMotor(14);
    BLDCDriver3PWM driver = BLDCDriver3PWM(4, 5, 6, 10);

    SimpleFOCDebug::enable(); /*!< Enable debug */
    Serial.begin(115200);

    driver.voltage_power_supply = 12;
    driver.voltage_limit = 2;
    driver.init({1, 2, 3}); /*!< Enable ledc channel 1,2,3 */
    motor.linkDriver(&driver);

    motor.velocity_limit = 200.0;
    motor.voltage_limit = 12.0;
    motor.controller = MotionControlType::velocity_openloop;

    motor.init();

    while (1)
    {
        motor.move(1.2f);
        vTaskDelay(1 / portTICK_PERIOD_MS);
    }
    driver.deinit();
}
