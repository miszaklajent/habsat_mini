#include "elrs.h"
#include "GPS.h"

#define ADDR_RX   0xEC

crsf_gps_t gps_for_elrs = {0};
crsf_link_t elrs_link = {0};
crsf_channels_t elrs_channels = {0};
uint8_t power_from_elrs;

void CRSF_telem_task(void *pvParameters) {
    for(;;) {
        // gps.latitude = 42.4242 * 10000000; //42.4242 deg
        // gps.longitude = 56.5656 * 10000000; //56.5656 deg
        // gps.altitude = 5 + 1000; //5m
        // gps.groundspeed = 420; //42km/h
        // gps.heading = 90 * 100; //90 deg NOT WORKING WELL NOW
        // gps.satellites = 8; //8 satellites

        gps_for_elrs.latitude = (int32_t)(hgps.latitude * 10000000);
        gps_for_elrs.longitude = (int32_t)(hgps.longitude * 10000000);
        gps_for_elrs.altitude = (int32_t)(hgps.altitude + 1000); // Add 1000 to avoid negative values
        gps_for_elrs.satellites = hgps.sats_in_use;

        CRSF_send_gps_data(ADDR_RX, &gps_for_elrs);

        vTaskDelay(200 / portTICK_PERIOD_MS);
    }
}

void CRSF_data_task(void *pvParameters) {
    for(;;) {
        CRSF_receive_channels(&elrs_channels);
        CRSF_receive_link(&elrs_link);

        // printf("received channel 1: %d\n", elrs_channels.ch1);
        // printf("received channel 6: %d\n", elrs_channels.ch6);
        vTaskDelay(100 / portTICK_PERIOD_MS);
    }
}

void CRSF_setup() {
    crsf_config_t config = {
        .uart_num = ELRS_UART_PORT,
        .tx_pin = ELRS_TX_PIN,
        .rx_pin = ELRS_RX_PIN
    };
    CRSF_init(&config);

    printf("CRSF setup done\n");

    xTaskCreate(&CRSF_telem_task, "CRSF_telem_task", 4096, NULL, 5, NULL);
    xTaskCreate(&CRSF_data_task, "CRSF_telem_task", 4096, NULL, 5, NULL);

    printf("CRSF tasks created\n");
}
