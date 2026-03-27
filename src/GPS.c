#include "GPS.h"

// #define GPS_RX_PIN (5)         
// #define GPS_TX_PIN (17)        
// #define GPS_UART_PORT UART_NUM_1 
#define BUF_SIZE (1024)
// #define GPS_BAUD_RATE 115200

lwgps_t hgps;
uint8_t gps_rx_buffer[128];
static QueueHandle_t gps_uart_queue;
uart_event_t gps_uart_event;
static TickType_t last_print_time = 0;

void GPS_task(void *pvParameters){
    for(;;){
        if (xQueueReceive(gps_uart_queue, (void *)&gps_uart_event, (TickType_t)portMAX_DELAY)) {
            bzero(gps_rx_buffer, sizeof(gps_rx_buffer));
            if (gps_uart_event.type == UART_DATA) {
                int rx_bytes = uart_read_bytes(GPS_UART_PORT, gps_rx_buffer, sizeof(gps_rx_buffer), 100 / portTICK_PERIOD_MS);
                
                if (rx_bytes > 0) {
                    for (int i = 0; i < rx_bytes; i++) {
                        lwgps_process(&hgps, &gps_rx_buffer[i], 1);
                    }
                    if (hgps.is_valid) {
                        TickType_t current_time = xTaskGetTickCount();
                        if (current_time - last_print_time >= pdMS_TO_TICKS(1000)) {
                            last_print_time = current_time;
                            #ifdef DEBUG
                            printf("Lat: %f | Lon: %f | Alt: %f m | Sats: %d | Time: %02d:%02d:%02d\n", 
                                hgps.latitude, 
                                hgps.longitude, 
                                hgps.altitude, 
                                hgps.sats_in_use,
                                hgps.hours, hgps.minutes, hgps.seconds);
                            #endif
                        }
                    }
                }
            }
        }
        vTaskDelay(10 / portTICK_PERIOD_MS);
    }
}

void GPS_setup(){

    lwgps_init(&hgps);

    uart_config_t uart_config = {
        .baud_rate = GPS_BAUD_RATE,
        .data_bits = UART_DATA_8_BITS,
        .parity    = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .source_clk = UART_SCLK_DEFAULT,
    };

    uart_param_config(GPS_UART_PORT, &uart_config);
    uart_set_pin(GPS_UART_PORT, GPS_TX_PIN, GPS_RX_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);
    uart_driver_install(GPS_UART_PORT, BUF_SIZE * 2, 0,10, &gps_uart_queue, 0);
    // uart_driver_install(GPS_UART_PORT, BUF_SIZE * 2, BUF_SIZE * 2, 10, &gps_uart_queue, 0);

    xTaskCreatePinnedToCore(&GPS_task, "GPS_task", 8192, NULL, 2, NULL, 0);
}