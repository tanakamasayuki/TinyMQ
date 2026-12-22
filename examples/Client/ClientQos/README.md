# ClientQos

[日本語](README.ja.md) | [All examples](../../README.md) | [Beginner's guide](../../../docs/guide-beginner.md)

Sends the same message with QoS 0, 1 and 2 in turn and prints the broker's confirmations.

## How it works

**QoS** is the promise about how surely a message is delivered.

| QoS | Promise | Good for |
|---|---|---|
| 0 | Sent and forgotten; may be lost | Readings sent again and again |
| 1 | A copy is kept until confirmed; may arrive twice | Most things |
| 2 | Arrives exactly once; takes two round trips | Where twice would hurt |

QoS applies separately from sender to broker and from broker to receiver. If the receiver subscribed with QoS 0, the last stretch is QoS 0.

## What you need

Boards: ESP32 / ESP32-S3 / Pico W / Pico 2 W (Wi-Fi), ESP32-P4 / CH32V307 / CH32V203RB (Ethernet).

Besides the board you need an MQTT broker: mosquitto on a PC ([how to set it up](../../../docs/guide-beginner.md#4-set-up-a-broker-on-a-pc)) or another board running [`BrokerBasic`](../../Broker/BrokerBasic/README.md).

## Settings

At the top of the sketch.

| Name | Meaning |
|---|---|
| `kWifiSsid` / `kWifiPass` | Your Wi-Fi (not used on Ethernet boards) |
| `kBroker` | The broker's name or address |

## Try it

```
QoS 0 sent, id 0
QoS 1 sent, id 1
confirmed 1
QoS 2 sent, id 2
confirmed 2
```

The QoS on the receiving side shows with `mosquitto_sub -h <broker> -t tinymq/qos -q 2 -F '%q %p'`.

## In the code

- For QoS 1 / 2, `publish()` returns a packet number. When `onPublished()` gets the same number, the broker has the message
- Unconfirmed messages are kept in the client's memory (by default 8 of them, 2048 bytes); when that is full, `publish()` returns −1
- The kept messages are sent again when reconnecting with a persistent session ([`ClientSession`](../ClientSession/README.md))

## Next

[`ClientRetain`](../ClientRetain/README.md) hands the last value to those who come later.
