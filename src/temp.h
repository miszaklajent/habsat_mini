#pragma once 

#include <stdio.h>
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "onewire_bus.h"
#include "ds18b20.h"
#include "pins.h"

extern float temperature;
extern int all_temps[TEMP_SENSOR_MAX_DEVICES];

void temp_setup();