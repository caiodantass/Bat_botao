#include "bat_button.h"

#include <stdbool.h>
#include <string.h>

#include "driver/gpio.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "gotham_protocol.h"
#include "mqtt_app.h"

static const char *TAG = "BAT_BUTTON_NODE";
static bool s_bat_signal_on;
static portMUX_TYPE s_state_mux = portMUX_INITIALIZER_UNLOCKED;

static bool payload_is(const char *data, int len, const char *literal)
{
    size_t n = strlen(literal);
    if (len < (int)n || memcmp(data, literal, n) != 0) {
        return false;
    }
    for (int i = (int)n; i < len; i++) {
        char c = data[i];
        if (c != '\0' && c != '\r' && c != '\n' && c != ' ') {
            return false;
        }
    }
    return true;
}

static void signal_set(bool on)
{
    taskENTER_CRITICAL(&s_state_mux);
    bool changed = s_bat_signal_on != on;
    s_bat_signal_on = on;
    taskEXIT_CRITICAL(&s_state_mux);

    if (changed) {
        ESP_LOGI(TAG, "Estado do sinal atualizado pelo broker: %s", on ? "ON" : "OFF");
    }
}

static bool signal_toggle(void)
{
    taskENTER_CRITICAL(&s_state_mux);
    s_bat_signal_on = !s_bat_signal_on;
    bool on = s_bat_signal_on;
    taskEXIT_CRITICAL(&s_state_mux);
    return on;
}

static void on_signal_message(const char *topic, int topic_len, const char *data, int data_len)
{
    if (topic_len != (int)strlen(GOTHAM_TOPIC_SIGNAL) ||
        memcmp(topic, GOTHAM_TOPIC_SIGNAL, (size_t)topic_len) != 0) {
        return;
    }
    if (payload_is(data, data_len, GOTHAM_MSG_SIGNAL_ON)) {
        signal_set(true);
    } else if (payload_is(data, data_len, GOTHAM_MSG_SIGNAL_OFF)) {
        signal_set(false);
    }
}

static void bat_button_task(void *pvParameters)
{
    (void)pvParameters;
    int last_state = 1;

    while (1) {
        int current_state = gpio_get_level((gpio_num_t)BAT_BUTTON_GPIO);

        if (current_state == 0 && last_state == 1) {
            vTaskDelay(pdMS_TO_TICKS(50));
            if (gpio_get_level((gpio_num_t)BAT_BUTTON_GPIO) == 0) {
                bool next_on = signal_toggle();
                const char *payload = next_on ? GOTHAM_MSG_SIGNAL_ON : GOTHAM_MSG_SIGNAL_OFF;

                mqtt_app_publish(GOTHAM_TOPIC_SIGNAL, payload, true);
                if (next_on) {
                    mqtt_app_publish(GOTHAM_TOPIC_ORIGEM, GOTHAM_MSG_ORIGEM_ON, false);
                }
                ESP_LOGI(TAG, "[ALERTA] Comissario Gordon acionou o Bat-Button! Publicado: %s", payload);

                while (gpio_get_level((gpio_num_t)BAT_BUTTON_GPIO) == 0) {
                    vTaskDelay(pdMS_TO_TICKS(10));
                }
            }
        }
        last_state = current_state;
        vTaskDelay(pdMS_TO_TICKS(100));
    }
}

void bat_button_init(void)
{
    gpio_config_t io_conf = {
        .pin_bit_mask = (1ULL << BAT_BUTTON_GPIO),
        .mode = GPIO_MODE_INPUT,
        .pull_up_en = GPIO_PULLUP_ENABLE,
        .pull_down_en = GPIO_PULLDOWN_DISABLE,
        .intr_type = GPIO_INTR_DISABLE,
    };
    gpio_config(&io_conf);
}

void bat_button_start(void)
{
    mqtt_app_subscribe(GOTHAM_TOPIC_SIGNAL, 1, on_signal_message);
    xTaskCreate(bat_button_task, "bat_button_task", 4096, NULL, 5, NULL);
}
