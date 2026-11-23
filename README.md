# Bat-Button — Node A

Firmware do botão (ESP32-S3, ESP-IDF 5.2.2). Wi-Fi, broker e GPIO já estão no código, em `components/gotham_protocol/include/gotham_protocol.h`. Não precisa de menuconfig.

Botão: GPIO 4 e GND (pull-up interno).

```text
idf.py build
idf.py -p COM flash monitor
```

Publica `BAT_SIGNAL_ON` / `BAT_SIGNAL_OFF` com retain em `gotham/dpgc/berg_caio/batsignal`. Ao ligar pelo botão, publica `BOTAO_ON` em `gotham/dpgc/berg_caio/origem`. Heartbeat 30 s em `gotham/dpgc/berg_caio/status`. Presença em `gotham/dpgc/berg_caio/availability/bat_button` (`ONLINE`, Last Will `OFFLINE`). Broker: `mqtt://192.168.1.107:1883`.
