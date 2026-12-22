# ClientSession

[日本語](README.ja.md) | [All examples](../../README.md) | [Beginner's guide](../../../docs/guide-beginner.md)

Disconnects for 10 seconds every 30. What was sent to `tinymq/inbox` meanwhile arrives when it is back.

## How it works

Normally a disconnect makes the broker forget the subscriptions, and messages sent meanwhile are lost. With a **persistent session** the broker remembers the subscriptions by client ID and keeps the QoS 1 / 2 messages.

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

Send something while it is `away`:

```sh
mosquitto_pub -h <broker> -t tinymq/inbox -q 1 -m "while you were out"
```

```
new session
away
session resumed
tinymq/inbox = while you were out
```

## In the code

- `setCleanSession(false)` makes the session persistent. Use the same client ID every time
- Subscribe and publish with QoS 1 or more; QoS 0 is not kept
- If the second argument of `onConnect()` is true, the earlier subscriptions are still there
- A broker keeps only so much. With MQTT 5.0, also say how long to keep the session, with `setSessionExpiry()`

## Next

To survive a restart of the broker as well: [`BrokerPersist`](../../Broker/BrokerPersist/README.md).
