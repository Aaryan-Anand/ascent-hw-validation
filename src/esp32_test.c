#include "esp_system.h"
#include "esp_flash.h"
#include "esp_chip_info.h"
#include "esp_psram.h"
#include "esp_heap_caps.h"
#include "ascent_r2_hardware_definition.h"
#include "i2c_manager.h"
#include "driver/spi_master.h"
#include "manual_spi_bus.h"

// Add these device-specific commands
#define W25Q512_READ_ID_CMD         0x9F    // Read JEDEC ID command
#define RFM95_READ_VERSION_CMD      0x42    // Read version register
#define RFM95_VERSION               0x11    // Expected version for RFM95W

// Add these commands for the flash chip
#define W25Q512_WRITE_ENABLE    0x06    // Write enable command
#define W25Q512_STATUS_REG3     0x15    // Read Status Register 3
#define W25Q512_WRITE_REG3      0x11    // Write Status Register 3
#define W25Q512_4BYTE_MODE      0xB7    // Enter 4-byte address mode

void validate_esp32(void) {
    /* Print chip information */
    esp_chip_info_t chip_info;
    esp_chip_info(&chip_info);
    
    printf("\n=== ESP32 System Information ===\n");
    
    uint32_t cpu_freq = CONFIG_ESP_DEFAULT_CPU_FREQ_MHZ;
    printf("CPU Clock Speed: %lu MHz\n", cpu_freq);
    
    if (chip_info.cores > 0) {
        printf("Number of Cores: %d\n", chip_info.cores);
    } else {
        printf("Error: Could not detect CPU cores\n");
    }
    
    uint32_t flash_size;
    esp_flash_get_size(NULL, &flash_size);
    flash_size = flash_size / (1024 * 1024);
    if (flash_size > 0) {
        printf("Flash Size: %lu MB\n", flash_size);
    } else {
        printf("Error: Could not detect flash size\n");
    }
    
    #ifdef CONFIG_SPIRAM
        size_t psram_size = esp_psram_get_size();
        size_t free_psram = heap_caps_get_free_size(MALLOC_CAP_SPIRAM);
        printf("PSRAM Size: %u MB\n", psram_size / (1024 * 1024));
        printf("Free PSRAM: %u MB\n", free_psram / (1024 * 1024));
        
        multi_heap_info_t info;
        heap_caps_get_info(&info, MALLOC_CAP_SPIRAM);
        printf("Largest free PSRAM block: %u bytes\n", info.largest_free_block);
    #else
        printf("PSRAM: Not enabled in config\n");
    #endif
    printf("==============================\n\n");
}

void scan_i2c_bus(void) {
    printf("\n=== I2C Bus Scanner ===\n");
    
    // Initialize I2C with hardware definitions
    esp_err_t ret = i2c_manager_init(I2C_MASTER_SDA_IO, 
                                   I2C_MASTER_SCL_IO, 
                                   I2C_MASTER_FREQ_HZ, 
                                   I2C_MASTER_PORT);
    if (ret != ESP_OK) {
        printf("Failed to initialize I2C bus\n");
        return;
    }

    uint8_t devices_found = 0;
    printf("\nScanning I2C bus (SDA: %d, SCL: %d)...\n", 
           I2C_MASTER_SDA_IO, I2C_MASTER_SCL_IO);
    
    for (uint8_t i = 0x08; i < 0x78; i++) {
        i2c_cmd_handle_t cmd = i2c_cmd_link_create();
        i2c_master_start(cmd);
        i2c_master_write_byte(cmd, (i << 1) | I2C_MASTER_WRITE, true);
        i2c_master_stop(cmd);
        
        ret = i2c_master_cmd_begin(I2C_MASTER_PORT, cmd, 10 / portTICK_PERIOD_MS);
        i2c_cmd_link_delete(cmd);
        
        if (ret == ESP_OK) {
            printf("Device found at address 0x%02X", i);
            
            // Print known device names based on your hardware definitions
            if (i == BNO055_I2C_ADDR) printf(" (BNO055 IMU)");
            else if (i == BMP390_I2C_ADDR) printf(" (BMP390L Barometer)");
            else if (i == H3LIS331DL_I2C_ADDR) printf(" (H3LIS331DL Accelerometer)");
            else if (i == SAM_M10Q_I2C_ADDR) printf(" (SAM-M10Q GPS)");
            
            printf("\n");
            devices_found++;
        }
    }
    
    if (devices_found == 0) {
        printf("No I2C devices found\n");
    } else {
        printf("Found %d device(s)\n", devices_found);
    }
    
    printf("========================\n\n");
}

void scan_spi_bus(void) {
    printf("\n=== SPI Bus Scanner ===\n");

    spi_bus_config_t bus_config = {
        .mosi_io_num = PIN_SPI_MOSI,
        .miso_io_num = PIN_SPI_MISO,
        .sclk_io_num = PIN_SPI_SCK,
        .quadwp_io_num = -1,
        .quadhd_io_num = -1,
        .max_transfer_sz = 4096
    };

    // Initialize SPI bus
    esp_err_t ret = spi_bus_initialize(SPI2_HOST, &bus_config, SPI_DMA_CH_AUTO);
    if (ret != ESP_OK) {
        printf("Failed to initialize SPI bus\n");
        return;
    }

    // Configure Flash device - Back to basics
    spi_device_interface_config_t flash_cfg = {
        .mode = 0,                    // Standard SPI mode 0
        .clock_speed_hz = 1000000,    // Keep 1MHz for now
        .spics_io_num = FLASH_CS,     // Let's go back to hardware CS
        .queue_size = 1,
        .command_bits = 8,            // Use command bits again
        .address_bits = 0,
        .dummy_bits = 0,
        .flags = SPI_DEVICE_NO_DUMMY | SPI_DEVICE_HALFDUPLEX  // Add HALFDUPLEX back
    };

    // Configure LoRa device - Updated configuration
    spi_device_interface_config_t lora_cfg = {
        .mode = 0,
        .clock_speed_hz = 1000000,    // Slower speed for debugging
        .spics_io_num = LORA_CS,
        .queue_size = 1,
        .command_bits = 8,
        .address_bits = 8,
        .flags = SPI_DEVICE_HALFDUPLEX
    };

    spi_device_handle_t flash_handle;
    spi_device_handle_t lora_handle;

    printf("\nScanning SPI devices...\n");

    // Updated Flash reading code
    if (spi_bus_add_device(SPI2_HOST, &flash_cfg, &flash_handle) == ESP_OK) {
        uint8_t status = 0;
        spi_transaction_t status_t = {
            .cmd = W25Q512_STATUS_REG3,
            .length = 0,
            .rxlength = 8,
            .rx_buffer = &status,
            .flags = 0
        };
        
        if (spi_device_polling_transmit(flash_handle, &status_t) == ESP_OK) {
            printf("Status Register 3: 0x%02X\n", status);
        }

        // Read JEDEC ID
        uint8_t jedec_id[3] = {0};
        spi_transaction_t jedec_t = {
            .cmd = W25Q512_READ_ID_CMD,
            .length = 0,
            .rxlength = 24,           // Read 3 bytes
            .rx_buffer = jedec_id,
            .flags = 0
        };

        if (spi_device_polling_transmit(flash_handle, &jedec_t) == ESP_OK) {
            printf("Device found on CS pin %d (Flash CS)\n", FLASH_CS);
            printf("JEDEC ID: 0x%02X 0x%02X 0x%02X\n", 
                   jedec_id[0], jedec_id[1], jedec_id[2]);
            if (jedec_id[0] == 0xEF && jedec_id[1] == 0x40 && jedec_id[2] == 0x20) {
                printf("Identified as Winbond W25Q512 (512Mbit/64MB)\n");
            }
        }
        spi_bus_remove_device(flash_handle);
    }

    // Updated LoRa reading code
    if (spi_bus_add_device(SPI2_HOST, &lora_cfg, &lora_handle) == ESP_OK) {
        uint8_t lora_version = 0;
        spi_transaction_t t = {
            .cmd = RFM95_READ_VERSION_CMD,
            .length = 0,           // We're only sending command
            .rxlength = 8,         // Receiving 1 byte
            .rx_buffer = &lora_version,
            .flags = 0
        };

        if (spi_device_polling_transmit(lora_handle, &t) == ESP_OK) {
            printf("\nDevice found on CS pin %d (LoRa CS)\n", LORA_CS);
            printf("Version register: 0x%02X (Expected: 0x%02X)\n", 
                   lora_version, RFM95_VERSION);
            if (lora_version == RFM95_VERSION) {
                printf("Identified as RFM95W/SX1276 LoRa module\n");
            } else {
                printf("New LoRa module version\n");
            }
        } else {
            printf("Failed to read LoRa version\n");
        }
        spi_bus_remove_device(lora_handle);
    }

    // Cleanup
    spi_bus_free(SPI2_HOST);
    printf("========================\n\n");
}

void test_flash_manual_spi(void) {
    printf("\n=== Manual SPI Flash Test ===\n");
    
    // Initialize manual SPI with flash pins
    esp_err_t ret = spi_init(PIN_SPI_MISO, 
                            PIN_SPI_MOSI, 
                            PIN_SPI_SCK, 
                            FLASH_CS);
    
    if (ret != ESP_OK) {
        printf("Failed to initialize manual SPI\n");
        return;
    }

    // First, let's check the current status
    spi_begin();
    spi_write_byte(W25Q512_STATUS_REG3);
    uint8_t status = spi_read_byte();
    spi_end();
    printf("Initial Status Register 3: 0x%02X\n", status);

    // Enable 4-byte addressing mode
    spi_begin();
    spi_write_byte(W25Q512_WRITE_ENABLE);
    spi_end();

    spi_begin();
    spi_write_byte(W25Q512_4BYTE_MODE);
    spi_end();

    // Now read JEDEC ID
    spi_begin();
    spi_write_byte(W25Q512_READ_ID_CMD);
    uint8_t jedec_id[3] = {0};
    jedec_id[0] = spi_read_byte();
    jedec_id[1] = spi_read_byte();
    jedec_id[2] = spi_read_byte();
    spi_end();

    printf("Flash JEDEC ID: 0x%02X 0x%02X 0x%02X\n", 
           jedec_id[0], jedec_id[1], jedec_id[2]);

    // Interpret the results
    if (jedec_id[0] == 0xEF) {
        printf("Manufacturer: Winbond\n");
        
        if (jedec_id[1] == 0x40) {
            printf("Memory Type: SPI Flash\n");
        }
        
        switch(jedec_id[2]) {
            case 0x17: printf("Capacity: 64Mb / 8MB\n"); break;
            case 0x18: printf("Capacity: 128Mb / 16MB\n"); break;
            case 0x19: printf("Capacity: 256Mb / 32MB\n"); break;
            case 0x20: printf("Capacity: 512Mb / 64MB\n"); break;
            default: printf("Unknown capacity code: 0x%02X\n", jedec_id[2]);
        }
    } else if (jedec_id[0] == 0x00) {
        printf("No response from flash chip or invalid JEDEC ID\n");
    } else {
        printf("Unknown manufacturer ID: 0x%02X\n", jedec_id[0]);
    }
    
    printf("========================\n\n");
}
