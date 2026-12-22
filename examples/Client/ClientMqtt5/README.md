# ClientMqtt5

[日本語](README.ja.md) | [All examples](../../README.md) | [Beginner's guide](../../../docs/guide-beginner.md)

Connects with MQTT 5.0 and sends a message with a note, "unit: C", and a lifetime of 60 seconds. It receives and prints it too.

## How it works

MQTT 5.0 lets a message carry **properties**: extra information without changing the content, or an expiry so that stale values are not delivered. TinyMQ's default is 3.1.1, which every broker speaks.

## What you need

Boards: ESP32 / ESP32-S3 / Pico W / Pico 2 W (Wi-Fi), ESP32-P4 / CH32V307 / CH32V203RB (Ethernet).

Besides the board you need an MQTT 5.0 broker: mosquitto 1.6 or later, or another board running [`BrokerBasic`](../../Broker/BrokerBasic/README.md).

## Settings

At the top of the sketch.

| Name | Meaning |
|---|---|
| `kWifiSsid` / `kWifiPass` | Your Wi-Fi (not used on Ethernet boards) |
| `kBroker` | The broker's name or address |

## Try it

```
21.5  unit: C
```

On a PC: `mosquitto_sub -h <broker> -V 5 -t tinymq/v5 -F '%p %P'`.

## In the code

- Call `setProtocolVersion(tinymq::kMqtt5)` before `connect()`
- Build the properties to send with `PropWriter`, read received ones with `PropReader`
- The code for 5.0 is only part of sketches that call `setProtocolVersion()`

## Next

The other features of 5.0 are in the [advanced guide](../../../docs/guide-advanced.md#6-mqtt-50).
