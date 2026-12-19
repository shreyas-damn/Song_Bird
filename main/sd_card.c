#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>
#include "sd_card.h"
#include "driver/spi_common.h"
#include "esp_err.h"
#include "hal/spi_types.h"
#include <driver/spi_master.h>
#include "esp_vfs_fat.h"
#include "sd_protocol_types.h"
#include "soc/gpio_num.h"
#include <sdmmc_cmd.h>
#include <driver/sdspi_host.h>

esp_err_t sd_card_init(void){
	spi_bus_config_t buscfg = {
		.mosi_io_num = 23,
		.miso_io_num = 19,
		.sclk_io_num = 18,
		.quadwp_io_num = -1,
		.quadhd_io_num = -1
	};
	
	esp_err_t ret = spi_bus_initialize(SPI2_HOST, 
		&buscfg, 
		 SPI_DMA_CH_AUTO);
		 
	if (ret != ESP_OK){
		return ret;
	}
	
	sdspi_device_config_t slot_config = SDSPI_DEVICE_CONFIG_DEFAULT();
	slot_config.gpio_cs = GPIO_NUM_5;
	slot_config.host_id = SPI2_HOST;
		
	sdmmc_host_t host = SDSPI_HOST_DEFAULT();
	host.slot = SPI2_HOST;
	host.max_freq_khz = 4000;
	
	esp_vfs_fat_mount_config_t mount_config;
	mount_config.format_if_mount_failed = false;
	mount_config.max_files = 5;
	mount_config.allocation_unit_size = 16*1024;
	
	sdmmc_card_t *card_ptr;
	char mount_path[] = "/sdcard";
	ret = esp_vfs_fat_sdspi_mount(
		mount_path, 
		&host, 
		&slot_config, 
		&mount_config,
		&card_ptr
	);	 
	if (ret != ESP_OK){
		return ret;
	}
	return ESP_OK;
}