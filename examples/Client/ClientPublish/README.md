# ClientPublish

[日本語](README.ja.md) | [All examples](../../README.md) | [Beginner's guide](../../../docs/guide-beginner.md)

Sends a number to the broker every 5 seconds with the topic `tinymq/count`. The simplest client, and a good first one to run.

## How it works

To **publish** is to hand the broker a message with a **topic**, a name that works like an address label. The sender does not know who receives it, and it is no error if nobody does.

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

Wait for the topic on the PC:

```sh
mosquitto_sub -h <broker> -t tinymq/count -v
```

`tinymq/count 0`, `tinymq/count 1` appear every 5 seconds. The serial port (115200 bps) shows:

```
TinyMQ ClientPublish
Address: 192.168.1.50
sent 0
sent 1
```

## In the code

- Call `mqtt.update()` from `loop()`, always and often. Receiving and keeping the connection alive happen in it, so keep long `delay()`s out of `loop()`
- The client ID (`setClientId()`) must be unique on the broker. When a second device uses the same one, the first is cut off
- `not connected, reason 0x80` means the broker was not reached: check the address and the PC's firewall

## Next

The receiving side is [`ClientSubscribe`](../ClientSubscribe/README.md); for certain delivery see [`ClientQos`](../ClientQos/README.md).
