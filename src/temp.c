#include "temp.h"

onewire_bus_handle_t bus = NULL;
onewire_bus_config_t bus_config = {
    .bus_gpio_num = TEMP_SENSOR_PIN,
    .flags = {
        .en_pull_up = true, // enable the internal pull-up resistor in case the external device didn't have one
    }
};
onewire_bus_rmt_config_t rmt_config = {
    .max_rx_bytes = 10, // 1byte ROM command + 8byte ROM number + 1byte device command
};

int ds18b20_device_num = 0;
float temperature;
int all_temps[TEMP_SENSOR_MAX_DEVICES];
ds18b20_device_handle_t ds18b20s[TEMP_SENSOR_MAX_DEVICES];
onewire_device_iter_handle_t iter = NULL;
onewire_device_t next_onewire_device;
esp_err_t search_result = ESP_OK;


static const char *TAG = "example";

void temp_task(void *pvParameters) {
    for(;;) {
        vTaskDelay(pdMS_TO_TICKS(1000));

        // trigger temperature conversion for all sensors on the bus
        ESP_ERROR_CHECK(ds18b20_trigger_temperature_conversion_for_all(bus));
        for (int i = 0; i < ds18b20_device_num; i ++) {
            ESP_ERROR_CHECK(ds18b20_get_temperature(ds18b20s[i], &temperature));
            #ifdef DEBUG
            ESP_LOGI(TAG, "temperature read from DS18B20[%d]: %.2fC", i, temperature);
            #endif
            all_temps[i] = (int)(temperature*10); // store temperature as integer in centi-degree to avoid floating point issues when sending over mesh network
        }
    }
    
}

void temp_setup()
{
    // install 1-wire bus

    ESP_ERROR_CHECK(onewire_new_bus_rmt(&bus_config, &rmt_config, &bus));
    #ifdef DEBUG
    ESP_LOGI(TAG, "1-Wire bus installed on GPIO%d", TEMP_SENSOR_PIN);
    #endif



    // create 1-wire device iterator, which is used for device search
    ESP_ERROR_CHECK(onewire_new_device_iter(bus, &iter));
    #ifdef DEBUG
    ESP_LOGI(TAG, "Device iterator created, start searching...");
    #endif
    do {
        search_result = onewire_device_iter_get_next(iter, &next_onewire_device);
        if (search_result == ESP_OK) { // found a new device, let's check if we can upgrade it to a DS18B20
            ds18b20_config_t ds_cfg = {};
            onewire_device_address_t address;
            // check if the device is a DS18B20, if so, return the ds18b20 handle
            if (ds18b20_new_device_from_enumeration(&next_onewire_device, &ds_cfg, &ds18b20s[ds18b20_device_num]) == ESP_OK) {
                ds18b20_get_device_address(ds18b20s[ds18b20_device_num], &address);
                ESP_LOGI(TAG, "Found a DS18B20[%d], address: %016llX", ds18b20_device_num, address);
                ds18b20_device_num++;
                if (ds18b20_device_num >= TEMP_SENSOR_MAX_DEVICES) {
                    ESP_LOGI(TAG, "Max DS18B20 number reached, stop searching...");
                    break;
                }
            } else {
                #ifdef DEBUG
                ESP_LOGI(TAG, "Found an unknown device, address: %016llX", next_onewire_device.address);
                #endif
            }
        }
    } while (search_result != ESP_ERR_NOT_FOUND);
    ESP_ERROR_CHECK(onewire_del_device_iter(iter));
    #ifdef DEBUG
    ESP_LOGI(TAG, "Searching done, %d DS18B20 device(s) found", ds18b20_device_num);
    #endif

    xTaskCreate(&temp_task, "temp_task", 4096, NULL, 5, NULL);
}
