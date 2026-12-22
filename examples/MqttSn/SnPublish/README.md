# SnPublish

[日本語](README.ja.md) | [All examples](../../README.md) | [Beginner's guide](../../../docs/guide-beginner.md)

Sends two values every 5 seconds as UDP packets, without connecting. The smallest way to use TinyMQ.

## How it works

MQTT-SN has **QoS −1**: just send, no connection. Long topic names cannot be used; the topic is a **number** agreed with the gateway or a name of exactly **two characters**. There is no telling whether it arrived.

## What you need

Boards: ESP32 / ESP32-S3 / Pico W / Pico 2 W (Wi-Fi), ESP32-P4 / CH32V307 / CH32V203RB (Ethernet).

Besides the board you need an MQTT-SN gateway: write [`BrokerSn`](../../Broker/BrokerSn/README.md) to another board. What arrives shows on `BrokerSn`'s serial port.

## Settings

At the top of the sketch.

| Name | Meaning |
|---|---|
| `kWifiSsid` / `kWifiPass` | Your Wi-Fi (not used on Ethernet boards) |
| `kGateway` | The address of the gateway (the board running [`BrokerSn`](../../Broker/BrokerSn/README.md)) |

## Try it

`BrokerSn`'s serial port shows:

```
sensors/temperature = 21.5
up = 15
```

## In the code

- Number 1 is `sensors/temperature` because `BrokerSn` says so with `addPredefinedTopic(1, "sensors/temperature")`
- Nothing is received or kept alive, so there is no `update()`: the device can sleep right after sending
- Built with `-DTINYMQ_SN_CLIENT_LEVEL=0` it needs fewer buffers too ([how to pass settings](../../../docs/guide-advanced.md#2-memory-and-configuration))

## Next

To send with confirmation, or to receive: [`SnSubscribe`](../SnSubscribe/README.md).
