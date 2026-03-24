#pragma once
#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/uart.h"
#include "lwgps/lwgps.h"
#include "pins.h"

extern lwgps_t hgps;

void GPS_setup();