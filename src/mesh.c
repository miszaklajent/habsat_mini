#include "mesh.h"
#include "elrs.h"
#include "temp.h"

// #define MESH_UART_PORT UART_NUM_0
#define RX_BUF_SIZE 1024

int power = 0;
// int hard_mesh_tx_pin = -1;
// int hard_mesh_rx_pin = 26;
uint16_t last_SW_state =0;
uint8_t tx_mesh_buffer[128];
uint8_t rx_mesh_buffer[128];
uint8_t rx_mesh_message[128];
uint8_t power_from_mesh;
static uint32_t mesh_telemetry_last_sent = 0;
extern crsf_channels_t elrs_channels;
static QueueHandle_t hard_mesh_uart_queue;
uart_event_t hard_mesh_event;

// uint8_t hard_mesh_rx_buf[RX_BUF_SIZE];

SoftwareUART Mesh_Suart = 
{
    .baud_rate = 9600,
    .rx_buff_size = 512,
    .tx_pin = MESH_SOFT_TX_PIN,
    .rx_pin = MESH_SOFT_RX_PIN,// 26, // losowy pin 
};

uart_config_t Mesh_Huart_config = {
    .baud_rate = 9600,
    .data_bits = UART_DATA_8_BITS,
    .parity = UART_PARITY_DISABLE,
    .stop_bits = UART_STOP_BITS_1,
    .flow_ctrl = UART_HW_FLOWCTRL_DISABLE
};

void MESH_telem_task(void *pvParameters) {
    for(;;) {
        if(elrs_channels.ch6 != last_SW_state) {
            
            printf("Received new position: %d\n", elrs_channels.ch6);
            printf("last position: %d\n", last_SW_state);
            last_SW_state = elrs_channels.ch6;
            printf("current position: %d\n\n", last_SW_state);

            switch (elrs_channels.ch6) {
                case 172:
                    power = 1; // Power level 1
                    break;
                case 500:
                    power = 2; // Power level 2
                    break;
                case 828:
                    power = 3; // Power level 3
                    break;
                case 1154:  
                    power = 4; // Power level 4
                    break;
                case 1482:
                    power = 5; // Power level 5
                    break;             
                default:
                    break;
            }
            printf("Position changed: %d\n", power);
            bzero(tx_mesh_buffer, sizeof(tx_mesh_buffer));
            sprintf((char*)tx_mesh_buffer, "Position changed: %d\n", power);
            printf((char*)tx_mesh_buffer);
            software_uart_tx(&Mesh_Suart,tx_mesh_buffer,64);
            // vTaskDelay(1000 / portTICK_PERIOD_MS);
        }

        //send temperature data every 5 seconds
        
        uint32_t current_time = xTaskGetTickCount();
        if (current_time - mesh_telemetry_last_sent > pdMS_TO_TICKS(10000)) {
            bzero(tx_mesh_buffer, sizeof(tx_mesh_buffer));
            sprintf((char*)tx_mesh_buffer, "Temperature: %.1fC\n", all_temps[0]/10.0);
            printf((char*)tx_mesh_buffer);
            software_uart_tx(&Mesh_Suart,tx_mesh_buffer,64);
            mesh_telemetry_last_sent = current_time;
        }
        vTaskDelay(10 / portTICK_PERIOD_MS);
    }
}

void MESH_rx_task(void *pvParameters) {
    for(;;) {
        if (xQueueReceive(hard_mesh_uart_queue, (void *)&hard_mesh_event, (TickType_t)portMAX_DELAY))
        {
            bzero(rx_mesh_buffer, sizeof(rx_mesh_buffer));
            if (hard_mesh_event.type == UART_DATA)
            {
                // ESP_LOGI(TAG, "[UART DATA]: %d", event.size);
                int len = uart_read_bytes(MESH_UART_PORT, rx_mesh_buffer, hard_mesh_event.size, portMAX_DELAY);

                

                // int len = software_uart_rx_read(&Mesh_Suart, rx_mesh_buffer, 20);
                if (len > 9) 
                {
                    int message_len = len - 9;
                    if (message_len > sizeof(rx_mesh_message) - 1) {
                        message_len = sizeof(rx_mesh_message) - 1;
                    }
                    memcpy(rx_mesh_message, &rx_mesh_buffer[9], message_len);
                    rx_mesh_message[message_len] = '\0';
                    
                    // ESP_LOGI(TAG, "Received: %02X", buffer);
                    printf("Received: %s\n", rx_mesh_message);
                    
                    char copy_back_buf[23]; // Increased size to accommodate the full string
                    sprintf(copy_back_buf, "copy that: %d", rx_mesh_message[0]);
                    software_uart_tx_str(&Mesh_Suart, copy_back_buf);
                }
            }
        }
        vTaskDelay(10 / portTICK_PERIOD_MS);
    }
}

void mesh_setup(){
    software_uart_init(&Mesh_Suart);

    uart_param_config(MESH_UART_PORT, &Mesh_Huart_config);
    uart_set_pin(MESH_UART_PORT, MESH_HARD_TX_PIN, MESH_HARD_RX_PIN, UART_PIN_NO_CHANGE, UART_PIN_NO_CHANGE);
    uart_driver_install(MESH_UART_PORT, RX_BUF_SIZE, RX_BUF_SIZE, 10, &hard_mesh_uart_queue, 0);

    xTaskCreatePinnedToCore(&MESH_telem_task, "MESH_telem_task", 4096, NULL, 5, NULL, 1);
    xTaskCreate(&MESH_rx_task, "MESH_rx_task", 2048, NULL, 5, NULL);

}