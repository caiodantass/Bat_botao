# Bat-Button — Node A

Firmware do botão (ESP32-S3, ESP-IDF 5.2.2). Wi-Fi e broker ficam no menuconfig, igual ao Bat-Sinal. O GPIO do botão também.

Botão: GPIO 4 e GND (pull-up interno).

```text
idf.py set-target esp32s3
idf.py menuconfig
```

Em **Bat-Button Configuration**, preencher SSID e senha. Isso grava o `sdkconfig` local (não vai no git). Sem isso o build sobe com SSID vazio e a placa não conecta.

```text
idf.py build
idf.py -p COM flash monitor
```

No `MQTT_EVENT_CONNECTED` publica `ONLINE` (retain) em `gotham/dpgc/berg_caio/availability/bat_button` e se inscreve em `gotham/dpgc/berg_caio/batsignal`. Last Will: `OFFLINE`. Client id: `bat_button`.

Publica `BAT_SIGNAL_ON` / `BAT_SIGNAL_OFF` com retain em `gotham/dpgc/berg_caio/batsignal`. Ao ligar pelo botão, publica `BOTAO_ON` em `gotham/dpgc/berg_caio/origem`. Heartbeat 30 s em `gotham/dpgc/berg_caio/status`. Broker padrão: `mqtt://192.168.1.107:1883`.
