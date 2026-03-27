#pragma once 

// #define DEBUG

#define GPS_RX_PIN 38   //5
#define GPS_TX_PIN 39   //17
#define GPS_BAUD_RATE 115200
#define GPS_UART_PORT UART_NUM_1 

#define ELRS_TX_PIN 12  // niebieski 4
#define ELRS_RX_PIN 13  // zolty 3
#define ELRS_UART_PORT UART_NUM_2

#define MESH_UART_PORT UART_NUM_0
#define MESH_SOFT_TX_PIN 8 //niebieski  21
#define MESH_HARD_RX_PIN 14// zolty 26

#define MESH_SOFT_RX_PIN 10 //33 // dummy pin

#ifndef DEBUG
#define MESH_HARD_TX_PIN 8 // disale pin for hard TX
#endif

#ifdef DEBUG
#define MESH_HARD_TX_PIN -1
#endif


#define VTX_UART_TX_PIN 6
#define VTX_UART_RX_PIN 9 // dymmy pin
#define VTX_MOSFET_PIN 5

#define TEMP_SENSOR_PIN 18  //2
#define TEMP_SENSOR_MAX_DEVICES 1