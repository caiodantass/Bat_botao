#include "bat_button.h"
#include "esp_err.h"
#include "esp_log.h"
#include "gotham_protocol.h"
#include "heartbeat.h"
#include "mqtt_app.h"
#include "nvs_flash.h"
#include "wifi_sta.h"

static const char *TAG = "bat_button";

void app_main(void)
{
    ESP_LOGI(TAG, "Bat-Button Node A | target=esp32s3 | BUTTON GPIO=%d | broker=%s",
             CONFIG_BAT_BUTTON_GPIO, CONFIG_BAT_MQTT_BROKER_URI);
    if (CONFIG_BAT_WIFI_SSID[0] == '\0') {
        ESP_LOGE(TAG, "Wi-Fi SSID vazio! Rode: idf.py menuconfig -> Bat-Button Configuration");
    } else {
        ESP_LOGI(TAG, "Wi-Fi SSID: %s", CONFIG_BAT_WIFI_SSID);
    }

    esp_err_t ret = nvs_flash_init();
    if (ret == ESP_ERR_NVS_NO_FREE_PAGES || ret == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        ESP_ERROR_CHECK(nvs_flash_erase());
        ret = nvs_flash_init();
    }
    ESP_ERROR_CHECK(ret);

    bat_button_init();
    wifi_sta_start();
    mqtt_app_start(bat_button_on_signal);
    bat_button_start();
    heartbeat_start();
}
