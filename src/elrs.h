#pragma once 
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"
#include "ESP_CRSF.h"
#include "pins.h"

extern crsf_channels_t elrs_channels;
extern crsf_link_t elrs_link;
extern uint8_t power_from_elrs;

void CRSF_setup();