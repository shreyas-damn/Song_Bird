#ifndef FILE_OPS_H
#define FILE_OPS_H
#include "esp_err.h"
esp_err_t read_sd(const char *);
esp_err_t write_sd(const char *);
esp_err_t append_sd(const char *);
#endif
