# BrokerSn

[日本語](README.ja.md) | [All examples](../../README.md) | [Beginner's guide](../../../docs/guide-beginner.md)

Accepts both the usual MQTT (TCP, port 1883) and MQTT-SN (UDP, port 1884) and prints everything that comes in.

## How it works

**MQTT-SN** is MQTT for small devices: short UDP packets, with numbers in place of long topic names. The **gateway** in this example translates, so MQTT-SN devices and MQTT clients share the same topics.

## What you need

Boards: ESP32 / ESP32-S3 / Pico W / Pico 2 W (Wi-Fi), ESP32-P4 / CH32V307 (Ethernet).

Besides the board you need an MQTT-SN device: write [`SnPublish`](../../MqttSn/SnPublish/README.md) to another board. Replace `192.168.1.20` with the address the board prints.

## Settings

At the top of the sketch.

| Name | Meaning |
|---|---|
| `kWifiSsid` / `kWifiPass` | Your Wi-Fi (not used on Ethernet boards) |

## Try it

With `SnPublish` running, the serial port shows:

```
Broker at 192.168.1.20
sensors/temperature = 21.5
up = 15
```

Ordinary MQTT clients receive the same:

```sh
mosquitto_sub -h 192.168.1.20 -t '#' -v
```

## In the code

- Adding a `TinyMQSnListener` opens one more entrance. Sketches without one do not contain its code
- `addPredefinedTopic(1, ...)` agrees on what a number means, so devices can send without connecting
- **MQTT-SN has neither encryption nor passwords.** Use it on a closed network or inside a [TinyWG](https://github.com/tanakamasayuki/TinyWG) tunnel

## Next

The device's side: [`SnPublish`](../../MqttSn/SnPublish/README.md), [`SnSubscribe`](../../MqttSn/SnSubscribe/README.md), [`SnSleep`](../../MqttSn/SnSleep/README.md).
