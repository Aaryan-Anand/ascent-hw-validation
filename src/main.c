/*
 * SPDX-FileCopyrightText: 2010-2022 Espressif Systems (Shanghai) CO LTD
 *
 * SPDX-License-Identifier: CC0-1.0
 */

#include <stdio.h>
#include <inttypes.h>
#include "sdkconfig.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_chip_info.h"
#include "esp_flash.h"
#include "esp_system.h"
#include "ascent_r2_hardware_definition.h"  // Hardware definitions
#include "driver_bno055.h"                  // BNO055 driver

void app_main(void)
{
    printf("Initializing sensors...\n");

    // Initialize BNO055 with pins from hardware definition
    esp_err_t ret = bno055_init(I2C_MASTER_SDA_IO, 
                               I2C_MASTER_SCL_IO, 
                               I2C_MASTER_PORT, 
                               I2C_MASTER_FREQ_HZ);
    if (ret != ESP_OK) {
        printf("Failed to initialize BNO055\n");
        return;
    }

    // Set BNO055 mode
    bno055_set_mode(NDOF);

    // Main loop
    while (1) {
        uint8_t sys, gyro, accel, mag;
        bno055_get_calib(&sys, &gyro, &accel, &mag);
        printf("Calibration - Sys:%d Gyro:%d Accel:%d Mag:%d\n", 
               sys, gyro, accel, mag);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
