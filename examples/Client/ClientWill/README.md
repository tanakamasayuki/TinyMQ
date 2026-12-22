# ClientWill

[日本語](README.ja.md) | [All examples](../../README.md) | [Beginner's guide](../../../docs/guide-beginner.md)

Publishes `online` to `tinymq/status` when it connects. Pull the plug, and the broker publishes `offline` in its place.

## How it works

A **will** is a message left with the broker when connecting. If the client goes silent without a proper goodbye, the broker sends it on the client's behalf. No other device has to watch whether this one is alive.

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

Watch the status on the PC and cut the board's power.

```sh
mosquitto_sub -h <broker> -t tinymq/status -v
```

```
tinymq/status online
tinymq/status offline     <- some 15 seconds after
```

## In the code

- Call `setWill()` before `connect()`
- It is noticed after 1.5 times the keep alive; a shorter one notices sooner at the cost of more traffic
- Both messages are retained, so whoever looks later sees the current state
- No will is sent after `disconnect()`

## Next

Together with [`ClientReconnect`](../ClientReconnect/README.md) the status returns to `online` when the device does.
