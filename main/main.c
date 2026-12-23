#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>
#include "driver/uart_vfs.h"
#include "esp_err.h"
#include "hal/uart_types.h"
#include "sd_card.h"
#include "file_ops.h"
#include "driver/uart.h"
#include "esp_vfs_dev.h"


void app_main(void) {
	esp_err_t uart_ret = uart_driver_install(
		UART_NUM_0,
		1024,
		0,
		0,
		NULL,
		0	
	);
	uart_vfs_dev_use_driver(UART_NUM_0);
	printf("UART Driver Result: %s\n", esp_err_to_name(uart_ret));
	
	//SD CARD INITIALIZATION
	esp_err_t ret = sd_card_init();
	if (ret != ESP_OK){
		printf("ERROR: Mount Failed\n");
		return;
	}
		printf("Successfully Mounted\n");
	
	//APPEND OPERATION
	if (append_sd("/sdcard/test.txt") == ESP_OK ) {
		printf("APPEND: SUCCESS\n");
	}

	else {
		printf("FAILED: failed to append to source\n");
	}
	
	//READ OPERATION
	if (read_sd("/sdcard/test.txt") == ESP_OK ) {
		printf("READ: SUCCESS\n");
	}
	
	else {
		printf("FAILED: failed to read source\n");
	}
}
