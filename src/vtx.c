#include "vtx.h"

uint8_t vtx_enable = 0;
uint8_t vtx_power = 1;


void vtx_task(void *pvParameters) {
    while (1) {
        gpio_set_level(VTX_MOSFET_PIN, vtx_enable ? 1 : 0);
        #ifdef DEBUG
        printf("VTX power: %d, VTX enable: %d\n", vtx_power, vtx_enable);
        #endif
        trampSendPower(vtx_enable ? vtx_power : 1);
        vTaskDelay(500 / portTICK_PERIOD_MS);

    }
}

void vtx_setup() {
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << VTX_MOSFET_PIN), //
        .mode = GPIO_MODE_OUTPUT,
        .pull_up_en = GPIO_PULLUP_DISABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE
    };
    gpio_config(&io_conf);

    trampInit();
    #ifdef DEBUG
    printf("VTX setup done\n");
    #endif
    xTaskCreate(&vtx_task, "vtx_task", 2048, NULL, 5, NULL);
}