#pragma once

#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef void (*mqtt_app_message_cb_t)(const char *topic, int topic_len,
                                      const char *data, int data_len);

void mqtt_app_start(void);
bool mqtt_app_is_connected(void);
int mqtt_app_publish(const char *topic, const char *payload, bool retain);
void mqtt_app_subscribe(const char *topic, int qos, mqtt_app_message_cb_t cb);

#ifdef __cplusplus
}
#endif
