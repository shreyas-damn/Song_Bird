#include "file_ops.h"
#include <stdio.h>
#include <esp_err.h>


esp_err_t read_sd(const char *path) {
	FILE *sd = fopen(path, "r");
	if (sd == NULL){
		printf("Failed to open file");
		return ESP_FAIL;
	}
	char buffer[128];
	char *read_data = fgets(buffer, 128, sd);
	if (read_data == NULL) {
		printf("File Empty");
		fclose(sd);
		return ESP_FAIL;
	}
	while(fgets(buffer, 128, sd)) {
		printf("%s",read_data);
		}
	fclose(sd);
	return ESP_OK;
}


esp_err_t write_sd(const char *path) {
	FILE *sd = fopen(path,"w");
	if (sd == NULL) {
		printf("Failed to open file");
		return ESP_FAIL;
	}
	char buffer[128];
	fgets(buffer, sizeof(buffer),stdin);
	fputs(buffer, sd);
	fclose(sd);
	return ESP_OK;
}

	esp_err_t append_sd(const char *path) {
	FILE *sd = fopen(path,"a");
	if (sd == NULL) {
		printf("Failed to open file");
		return ESP_FAIL;
	}
	char buffer[128];
	if(fgets(buffer, sizeof(buffer),stdin) == NULL) {
		printf("Input Failed\n");
		fclose(sd);
		return ESP_FAIL;
	}
	fputs(buffer, sd);
	fclose(sd);
	return ESP_OK;
}