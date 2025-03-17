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
#include "driver_BMP390L.h"

void BMPTest(void);
void BNOTest(void);

void app_main(void) {
    // Add delay to allow serial to initialize
    vTaskDelay(pdMS_TO_TICKS(1000));
    
    printf("\n\n\nStarting application...\n");
    fflush(stdout);
    vTaskDelay(pdMS_TO_TICKS(500)); 
    i2c_config_t conf = {
        .mode = I2C_MODE_MASTER,
        .sda_io_num = I2C_MASTER_SDA_IO,
        .scl_io_num = I2C_MASTER_SCL_IO,
        .master.clk_speed = I2C_MASTER_FREQ_HZ,
    };
    i2c_param_config(I2C_NUM_0, &conf);
    i2c_driver_install(I2C_NUM_0, I2C_MODE_MASTER, 0, 0, 0);
    // Initialize BNO055 first
    BNOTest();
    
    // Then initialize and test BMP390L
    BMPTest();
}

void BMPTest() {
    vTaskDelay(pdMS_TO_TICKS(1000));
    
    printf("\n\n=== BMP390L Hardware Test ===\n");
    fflush(stdout);
    vTaskDelay(pdMS_TO_TICKS(100));
    
    // Initialize sensor
    printf("Initializing BMP390L with SDA=%d, SCL=%d, Port=%d...\n", 
           I2C_MASTER_SDA_IO, I2C_MASTER_SCL_IO, I2C_MASTER_PORT);
    fflush(stdout);
    
    esp_err_t ret = bmp390_init(I2C_MASTER_SDA_IO, I2C_MASTER_SCL_IO, I2C_MASTER_PORT, I2C_MASTER_FREQ_HZ);
    if (ret != ESP_OK) {
        printf("Failed to initialize BMP390L (error: %d)\n", ret);
        fflush(stdout);
        return;
    }
    printf("BMP390L initialization successful\n\n");
    fflush(stdout);
    vTaskDelay(pdMS_TO_TICKS(100));

    // Read and print all current configurations
    printf("=== Current Sensor Configuration ===\n");
    fflush(stdout);

    // 1. Chip ID and Revision ID
    uint8_t chip_id, rev_id;
    ret = bmp390_get_chip_id(&chip_id);
    ret |= bmp390_get_rev_id(&rev_id);
    printf("Chip ID: 0x%02X\n", chip_id);
    printf("Revision ID: 0x%02X\n", rev_id);
    fflush(stdout);
    vTaskDelay(pdMS_TO_TICKS(100));

    // 2. Power Control Settings
    bmp390_pwr_ctrl_t pwr_ctrl;
    ret = bmp390_get_pwr_ctrl(&pwr_ctrl);
    printf("Power Control:\n");
    printf("  - Pressure Enabled: %s\n", pwr_ctrl.press_en ? "Yes" : "No");
    printf("  - Temperature Enabled: %s\n", pwr_ctrl.temp_en ? "Yes" : "No");
    printf("  - Mode: %d (0=Sleep, 1=Forced, 3=Normal)\n", pwr_ctrl.mode);
    fflush(stdout);
    vTaskDelay(pdMS_TO_TICKS(100));

    // 3. Oversampling Settings
    bmp390_osr_settings_t osr;
    ret = bmp390_get_osr(&osr);
    printf("Oversampling:\n");
    printf("  - Pressure: %d (0=x1, 1=x2, 2=x4, 3=x8, 4=x16, 5=x32)\n", osr.press_os);
    printf("  - Temperature: %d (0=x1, 1=x2, 2=x4, 3=x8, 4=x16, 5=x32)\n", osr.temp_os);
    fflush(stdout);
    vTaskDelay(pdMS_TO_TICKS(100));

    // 4. Output Data Rate
    bmp390_odr_t odr;
    ret = bmp390_get_odr(&odr);
    printf("Output Data Rate: %d\n", odr);
    printf("  (0=200Hz, 1=100Hz, 2=50Hz, 3=25Hz, 4=12.5Hz, 5=6.25Hz, etc)\n");
    fflush(stdout);
    vTaskDelay(pdMS_TO_TICKS(100));

    // 5. Filter Configuration
    bmp390_config_t config;
    ret = bmp390_get_config(&config);
    printf("IIR Filter: %d\n", config.iir_filter);
    printf("  (0=Bypass, 1=Coeff2, 2=Coeff4, 3=Coeff8, 4=Coeff16, etc)\n");
    fflush(stdout);
    vTaskDelay(pdMS_TO_TICKS(100));

    // Add interrupt configuration check
    bmp390_int_config_t int_cfg;
    ret = bmp390_get_int_config(&int_cfg);
    if (ret == ESP_OK) {
        printf("\nInterrupt Configuration:\n");
        printf("  - Data Ready Interrupt: %s\n", int_cfg.drdy_en ? "Enabled" : "Disabled");
        printf("  - FIFO Watermark Interrupt: %s\n", int_cfg.fwtm_en ? "Enabled" : "Disabled");
        printf("  - FIFO Full Interrupt: %s\n", int_cfg.ffull_en ? "Enabled" : "Disabled");
        printf("  - Interrupt Latching: %s\n", int_cfg.int_latch ? "Enabled" : "Disabled");
        printf("  - Output Type: %s\n", int_cfg.int_od ? "Open-Drain" : "Push-Pull");
        printf("  - Active Level: %s\n", int_cfg.int_level ? "High" : "Low");
    } else {
        printf("Failed to read interrupt configuration (error: %d)\n", ret);
    }
    fflush(stdout);
    vTaskDelay(pdMS_TO_TICKS(100));

    // 6. Error Register
    uint8_t err_reg;
    ret = bmp390_get_err_reg(&err_reg);
    printf("Error Register: 0x%02X\n", err_reg);
    fflush(stdout);
    vTaskDelay(pdMS_TO_TICKS(100));

    // 7. Status
    bmp390_status_t status;
    ret = bmp390_get_status(&status);
    printf("Command Ready Status: %s\n\n", status.cmd_rdy ? "Ready" : "Busy");
    fflush(stdout);
    vTaskDelay(pdMS_TO_TICKS(100));

    printf("=== Starting Test Readings ===\n\n");
    fflush(stdout);
    vTaskDelay(pdMS_TO_TICKS(500));
    
    // Continuous reading loop
    double pressure, temperature;
    for (int i = 0; i < 4; i++) {
        ret = bmp390_read_sensor_data(&pressure, &temperature);
        if (ret == ESP_OK) {
            printf("Pressure: %.2f hPa, Temperature: %.2f °C\n", pressure, temperature);
            fflush(stdout);
        } else {
            printf("Failed to read sensor data (error: %d)\n", ret);
            fflush(stdout);
        }
        vTaskDelay(pdMS_TO_TICKS(250));
    }
}

void BNOTest() {
    printf("\n=== BNO055 Hardware Test ===\n");
    fflush(stdout);

    // Initialize BNO055 with pins from hardware definition
    /*esp_err_t ret = bno055_init(I2C_MASTER_SDA_IO, 
                               I2C_MASTER_SCL_IO, 
                               I2C_MASTER_PORT, 
                               I2C_MASTER_FREQ_HZ);
    if (ret != ESP_OK) {
        printf("Failed to initialize BNO055\n");
        return;
    }*/

    // Set BNO055 mode
    bno055_set_mode(NDOF);

    // Main loop
    printf("Reading BNO055 data...\n");
    for(int i = 0; i < 10; i++) {
        // Read heading
        uint8_t eul_h_lsb = readRegister(BNO_EUL_HEADING_LSB_ADDR);
        uint8_t eul_h_msb = readRegister(BNO_EUL_HEADING_MSB_ADDR);

        // Read pitch
        uint8_t eul_p_lsb = readRegister(BNO_EUL_PITCH_LSB_ADDR);
        uint8_t eul_p_msb = readRegister(BNO_EUL_PITCH_MSB_ADDR);

        // Read roll
        uint8_t eul_r_lsb = readRegister(BNO_EUL_ROLL_LSB_ADDR);
        uint8_t eul_r_msb = readRegister(BNO_EUL_ROLL_MSB_ADDR);

        // Combine MSB and LSB into a single value
        int16_t heading = (eul_h_msb << 8) | eul_h_lsb;
        int16_t pitch = (eul_p_msb << 8) | eul_p_lsb;
        int16_t roll = (eul_r_msb << 8) | eul_r_lsb;

        printf("Heading: %d, Pitch: %d, Roll: %d\n", heading, pitch, roll);
        vTaskDelay(100 / portTICK_PERIOD_MS);
    }
    printf("\n");
}