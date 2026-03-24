#include "mesh.h"
#include "GPS.h"
#include "elrs.h"
#include "temp.h"
// #include "lwgps/lwgps.h"
// #include <stdio.h>
// #include "freertos/FreeRTOS.h"
// #include "freertos/task.h"
// #include "driver/uart.h"
// #include "softserial.h"
//
// SoftwareUART Suart = 
// {
//     .baud_rate = 38400,
//     .rx_buff_size = 512,
//     .tx_pin = 21,
//     .rx_pin = 26,
// };
//
// #include "ESP_CRSF.h"
// #define ADDR_RX   0xEC
//
// crsf_gps_t gps = {0};
// crsf_link_t link = {0};
// crsf_channels_t channels = {0};
//
// uint16_t last_pos = 0;
// uint8_t buffer[128];  //mesh
// uint8_t rx_mesh_buffer[128];  //mesh
// uint8_t rx_buffer[128];  //gps
//
// Define your pins and UART port
// #define GPS_RX_PIN (5)         // ESP RX receives from GPS TX
// #define GPS_TX_PIN (17)        // ESP TX (Optional, but good to define if connected)
// #define GPS_UART_PORT UART_NUM_1 
// #define BUF_SIZE (1024)
//
// The GM10 usually defaults to 115200 baud
// #define GPS_BAUD_RATE 115200
//
// Create a GPS instance
// lwgps_t hgps;
//
// int32_t latitude = 0;
// int32_t longitude = 0;
// int32_t altitude = 0;
// uint8_t satellites = 0;
//
// void CRSF_telem(void *pvParameters)
// {
//     while (1)
//     {
//         // gps.latitude = 42.4242 * 10000000; //42.4242 deg
//         // gps.longitude = 56.5656 * 10000000; //56.5656 deg
//         // gps.altitude = 5 + 1000; //5m
//         // gps.groundspeed = 420; //42km/h
//         // gps.heading = 90 * 100; //90 deg NOT WORKING WELL NOW
//         // gps.satellites = 8; //8 satellites
//
//         CRSF_send_gps_data(ADDR_RX, &gps);
//
//         vTaskDelay(200 / portTICK_PERIOD_MS);
//     }
// }
//
// void CRSF_data(void *pvParameters)
// {
//     while (1)
//     {
//         CRSF_receive_channels(&channels);
//         vTaskDelay(100 / portTICK_PERIOD_MS);
//     }
// }
// int power = 0;
// void MESH_telem(void *pvParameters)
// {
//     while (1)
//     {
//         if(channels.ch6 != last_pos) {
//             last_pos = channels.ch6;
//             switch (channels.ch6)
//             {
//                 case 172:
//                     power = 1; // Power level 1
//                     break;
//                 case 500:
//                     power = 2; // Power level 2
//                     break;
//                 case 828:
//                     power = 3; // Power level 3
//                     break;
//                 case 1154:  
//                     power = 4; // Power level 4
//                     break;
//                 case 1482:
//                     power = 5; // Power level 5
//                     break;
//                
//                 default:
//                     break;
//             }
//             // printf("Position changed: %d\n", power);
//             bzero(buffer, 128);
//             sprintf((char*)buffer, "Position changed: %d\n", power);
//             printf((char*)buffer);
//             software_uart_tx(&Suart,buffer,64);
//             // vTaskDelay(1000 / portTICK_PERIOD_MS);
//         }
//         int len = software_uart_rx_read(&Suart, rx_mesh_buffer, 20);
//         if (len > 0) 
//         {
//            
//             // ESP_LOGI(TAG, "Received: %02X", buffer);
//             printf("Received: %s\n", rx_mesh_buffer);
//            
//             char hex_str[20]; // Increased size to accommodate the full string
//             sprintf(hex_str, "copy that: %d", buffer[0]);
//             software_uart_tx_str(&Suart, hex_str);
//         }
//         vTaskDelay(10 / portTICK_PERIOD_MS);
//     }
// }
//
// void GPS(void *pvParameters)
// {
//     while (1)
//     {
//         int rx_bytes = uart_read_bytes(GPS_UART_PORT, rx_buffer, sizeof(rx_buffer), 100 / portTICK_PERIOD_MS);
//     
//         if (rx_bytes > 0) {
//             // Feed the data to LwGPS byte by byte
//             for (int i = 0; i < rx_bytes; i++) {
//                 lwgps_process(&hgps, &rx_buffer[i], 1);
//             }
//          
//             // Print your data (Checking if we have a valid fix first)
//             if (hgps.is_valid) {
//                 printf("Lat: %f | Lon: %f | Alt: %f m | Sats: %d | Time: %02d:%02d:%02d\n", 
//                        hgps.latitude, 
//                        hgps.longitude, 
//                        hgps.altitude, 
//                        hgps.sats_in_use,
//                        hgps.hours, hgps.minutes, hgps.seconds);
//
//                 // Update CRSF GPS data 
//                 gps.latitude = (int32_t)(hgps.latitude * 10000000);
//                 gps.longitude = (int32_t)(hgps.longitude * 10000000);
//                 gps.altitude = (int32_t)(hgps.altitude + 1000); // Add 1000 to avoid negative values
//                 gps.satellites = hgps.sats_in_use;
//             }
//         }
//         vTaskDelay(100 / portTICK_PERIOD_MS);
//     }
// }

void app_main() {

    vTaskDelay(pdMS_TO_TICKS(2000)); // Delay to allow for any initial setup

    GPS_setup();
    CRSF_setup();
    mesh_setup();
    temp_setup();


    // software_uart_init(&Suart);
    // Initialize the LwGPS library
    // crsf_config_t config = {
    //     .uart_num = UART_NUM_2,
    //     .tx_pin = 4,
    //     .rx_pin = 3
    // };
    // CRSF_init(&config);
    // lwgps_init(&hgps);
    // uart_config_t uart_config = {
    //     .baud_rate = GPS_BAUD_RATE,
    //     .data_bits = UART_DATA_8_BITS,
    //     .parity    = UART_PARITY_DISABLE,
    //     .stop_bits = UART_STOP_BITS_1,
    //     .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
    //     .source_clk = UART_SCLK_DEFAULT,
    // };
    // // Configure UART parameters
    // uart_param_config(GPS_UART_PORT, &uart_config);
    // // Set UART pins
    // uart_set_pin(GPS_UART_PORT, GPS_TX_PIN, GPS_RX_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE); 
    // // Install UART driver
    // uart_driver_install(GPS_UART_PORT, BUF_SIZE * 2, 0, 0, NULL, 0);
    // printf("GPS UART Initialized. Waiting for data...\n");
    // xTaskCreate(&CRSF_telem, "CRSF_telem_task", 4096, NULL, 5, NULL);
    // xTaskCreate(&CRSF_data, "CRSF_telem_task", 4096, NULL, 5, NULL);
    // xTaskCreatePinnedToCore(&MESH_telem, "MESH_telem_task", 4096, NULL, 5, NULL, 1);
    // xTaskCreatePinnedToCore(&GPS, "GPS_task", 8192, NULL, 5, NULL, 0);
    // while (1) {
    //     // Read data from the ESP32 UART  
    //     // Brief delay to feed the FreeRTOS watchdog
    //     vTaskDelay(pdMS_TO_TICKS(100));
    // }
}
