#pragma once
#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "pins.h"
#include "IRCTramp_driver.h"
#include "driver/gpio.h"

extern uint8_t vtx_power;
extern uint8_t vtx_enable;

void vtx_setup();