#include "elrs.h"
#include "GPS.h"
#include "temp.h"
#include "vtx.h"

#define ADDR_RX   0xEC

crsf_gps_t gps_for_elrs = {0};
crsf_link_t elrs_link = {0};
crsf_channels_t elrs_channels = {0};
crsf_battery_t elrs_battery = {0};
uint8_t power_from_elrs;
static uint32_t elrs_telemetry_last_sent = 0;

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
        gps_for_elrs.altitude = (int32_t)(hgps.altitude + 1000);
        gps_for_elrs.satellites = hgps.sats_in_use;

        CRSF_send_gps_data(ADDR_RX, &gps_for_elrs);

        uint32_t current_time = xTaskGetTickCount();
        if (current_time - elrs_telemetry_last_sent > pdMS_TO_TICKS(5000)) {
        elrs_battery.voltage = (uint16_t)(all_temps[0]); //We are sending temp as batt voltage like morons, cuz elrs doesnt support 0x0D type
        CRSF_send_battery_data(ADDR_RX, &elrs_battery);
        elrs_telemetry_last_sent = current_time;
        }

        vTaskDelay(200 / portTICK_PERIOD_MS);
    }
}

void CRSF_data_task(void *pvParameters) {
    for(;;) {
        CRSF_receive_channels(&elrs_channels);
        CRSF_receive_link(&elrs_link);

        vtx_enable = elrs_channels.ch7 > 1500 ? 1 : 0;

        switch (elrs_channels.ch6) {
            case 191:
                vtx_power = 1; 
                break;
            case 495:
                vtx_power = 2; 
                break;
            case 826:
                vtx_power = 3; 
                break;
            case 1156:  
                vtx_power = 4; 
                break;
            case 1487:
                vtx_power = 5; 
                break;
            case 1792:
                vtx_power = 1; 
                break;     
            default:
                vtx_power = 1;
                break;
        }
        #ifdef DEBUG
        printf("%d\n", elrs_channels.ch6);
        #endif

        #ifdef DEBUG
        // printf("received channel 1: %d\n", elrs_channels.ch1);
        // printf("received channel 6: %d\n", elrs_channels.ch6);
        #endif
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

    #ifdef DEBUG 
    printf("CRSF setup done\n"); 
    #endif

    xTaskCreate(&CRSF_telem_task, "CRSF_telem_task", 4096, NULL, 5, NULL);
    xTaskCreate(&CRSF_data_task, "CRSF_telem_task", 4096, NULL, 5, NULL);

    #ifdef DEBUG 
    printf("CRSF tasks created\n");
    #endif
}
