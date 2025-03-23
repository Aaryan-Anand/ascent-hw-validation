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
#include "i2c_manager.h"
#include "adc_oneshot.h"

#include "ascent_r2_hardware_definition.h"  // Hardware definitions

#include "test_functions.h"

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
<<<<<<< HEAD
    BuzzerTest();
    validate_esp32();
    scan_i2c_bus();
    scan_spi_bus();
    test_flash_manual_spi();
    BNOTest();
    LIS331Test();
    BMPTest();
    PSUTest();
    PyroTest();
=======
    // validate_esp32();
    // scan_i2c_bus();
    // scan_spi_bus();
    // test_flash_manual_spi();
    // BNOTest();
    // LIS331Test();
    // BMPTest();
    // PSUTest();
    // PyroTest();
>>>>>>> 3a666b584c21b30c77ef220bd7e9a0bf71dc9f28
    // Initialize ADC for reading GPIO2
    
}






/*adc_oneshot_unit_handle_t adc1_handle;
    adc_oneshot_unit_init_cfg_t adc_config = {
        .unit_id = ADC_UNIT_1,
        .ulp_mode = ADC_ULP_MODE_DISABLE,
    };
    ESP_ERROR_CHECK(adc_oneshot_new_unit(&adc_config, &adc1_handle));

    // Configure ADC channel
    adc_oneshot_chan_cfg_t channel_config = {
        .bitwidth = ADC_BITWIDTH_DEFAULT,
        .atten = ADC_ATTEN_DB_11
    };
    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc1_handle, ADC_CHANNEL_2, &channel_config));

    // Set up ADC calibration
    adc_cali_handle_t adc_cali_handle;
    adc_cali_curve_fitting_config_t cali_config = {
        .unit_id = ADC_UNIT_1,
        .chan = ADC_CHANNEL_2,
        .atten = ADC_ATTEN_DB_11,
        .bitwidth = ADC_BITWIDTH_DEFAULT
    };
    ESP_ERROR_CHECK(adc_cali_create_scheme_curve_fitting(&cali_config, &adc_cali_handle));

    // Continuously read and print voltage
    while(1) {
        int adc_raw;
        int voltage;
        ESP_ERROR_CHECK(adc_oneshot_read(adc1_handle, ADC_CHANNEL_2, &adc_raw));
        ESP_ERROR_CHECK(adc_cali_raw_to_voltage(adc_cali_handle, adc_raw, &voltage));
        printf("Voltage on GPIO2: %d mV\n", voltage);
        vTaskDelay(pdMS_TO_TICKS(1000));
    }*/