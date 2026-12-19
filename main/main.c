#include <stdio.h>
#include <stdbool.h>
#include <unistd.h>
#include "esp_err.h"
#include "sd_card.h"

void app_main(void) {
	esp_err_t ret = sd_card_init();
	if (ret != ESP_OK){
		printf("ERROR: Mount Failed");
	}
	else {
		printf("Successfully Mounted");
	}
}
