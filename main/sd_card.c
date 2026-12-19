#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>
#include "sd_card.h"
#include "driver/spi_common.h"
#include "esp_err.h"
#include "hal/spi_types.h"
#include <driver/spi_master.h>
#include "esp_vfs_fat.h"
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
		 
	sdspi_device_config_t slot_config;
	slot_config = SDSPI_DEVICE_CONFIG_DEFAULT()
	{                                                                          
		.host_id = SPI2_HOST,                                         			
		.gpio_cs = GPIO_NUM_5,                                                
		.gpio_cd = SDSPI_SLOT_NO_CD,                                        	 
		.gpio_wp = SDSPI_SLOT_NO_WP,                                           
		.gpio_int = GPIO_NUM_NC,                                               
		.gpio_wp_polarity = SDSPI_IO_ACTIVE_LOW,                               
		.duty_cycle_pos = 0,                                                   
		.wait_for_miso = 0,                                                    
	};
		
		
	
		 
	return ret;
		 
}