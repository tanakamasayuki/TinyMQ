# ClientRetain

[日本語](README.ja.md) | [All examples](../../README.md) | [Beginner's guide](../../../docs/guide-beginner.md)

Publishes to `tinymq/setting` with **retain** every 10 seconds, subscribes to it too, and prints whether a value was a stored one or a new one.

## How it works

An ordinary message only reaches those connected at that moment. With retain, the broker keeps the **last one** of each topic and hands it at once to anyone who subscribes later. Good for values like "the current setting" or "the current state".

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

Let it run for a while, then reset the board. Right after starting it gets the earlier value as `stored:`.

```
stored: saved at 40 s
new:    saved at 10 s
```

To delete the stored value, send an empty message with retain:

```sh
mosquitto_pub -h <broker> -t tinymq/setting -n -r
```

## In the code

- The last argument of `publish()`, `true`, is retain
- Only the last message is kept; there is no history
- `m.retain` is true on receipt when the value was a stored one

## Next

[`ClientWill`](../ClientWill/README.md) uses retain to tell that a device is gone.
