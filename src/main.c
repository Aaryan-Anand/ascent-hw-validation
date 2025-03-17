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
//#include "driver_bno055.h"                  // BNO055 driver
//#include "driver_BMP390L.h"
#include "i2c_manager.h"

// Function declarations
//void BNOTest(void);
//void BMPTest(void);
void validate_esp32(void);
void scan_i2c_bus(void);
void scan_spi_bus(void);
void test_flash_manual_spi(void);

void app_main(void) {
    // Add delay to allow serial to initialize
    vTaskDelay(pdMS_TO_TICKS(1000));
    
    printf("\n\n\nStarting application...\n");
    fflush(stdout);
    vTaskDelay(pdMS_TO_TICKS(500)); 
    esp_err_t ret = i2c_manager_init(I2C_MASTER_SDA_IO, I2C_MASTER_SCL_IO, I2C_MASTER_FREQ_HZ, I2C_NUM_0);
    if (ret != ESP_OK) {
        printf("Failed to initialize I2C\n");
        return;
    }
    // Then initialize and test BMP390L
    //BMPTest();
    // Initialize BNO055 first
    //BNOTest();
    validate_esp32();
    scan_i2c_bus();
    scan_spi_bus();
    test_flash_manual_spi();
}