#pragma once 

#define GPS_RX_PIN 5
#define GPS_TX_PIN 17
#define GPS_BAUD_RATE 115200
#define GPS_UART_PORT UART_NUM_1 

#define ELRS_TX_PIN 4
#define ELRS_RX_PIN 3
#define ELRS_UART_PORT UART_NUM_2

#define MESH_UART_PORT UART_NUM_0
#define MESH_SOFT_TX_PIN 21
#define MESH_SOFT_RX_PIN 33 // dummy pin
#define MESH_HARD_TX_PIN -1 // disale pin for hard TX
#define MESH_HARD_RX_PIN 26

#define VTX_UART_TX_PIN x
#define VTX_UART_RX_PIN x // dymmy pin
#define VTX_MOSFET_PIN x

#define TEMP_SENSOR_PIN 2
#define TEMP_SENSOR_MAX_DEVICES 1