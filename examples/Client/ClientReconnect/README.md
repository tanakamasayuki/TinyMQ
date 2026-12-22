# ClientReconnect

[日本語](README.ja.md) | [All examples](../../README.md) | [Beginner's guide](../../../docs/guide-beginner.md)

When the connection to the broker is lost, it says why and connects again by itself. Any device left running needs this.

## How it works

Sooner or later a connection breaks: the Wi-Fi hiccups, the broker restarts. Even with nothing to say, a client sends small checks (**keep alive**) and takes the connection for lost when no answer comes.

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

After `connected`, stop the broker and start it again:

```
connected
disconnected, reason 0x80
connected
```

## In the code

- With `setReconnectInterval(5000)`, `update()` tries again every 5 seconds. The default, 0, never does
- Unlike `connect()`, `connectAsync()` does not wait for the broker's answer. The TCP connect itself can still wait for the core's timeout when nobody is there
- A new session has no subscriptions, so subscribe in `onConnect()`. Done in `setup()`, nothing would arrive after a reconnect
- The meaning of `reason` is in the [reason codes](../../../docs/api.md#reason-codes): 0x80 is a broken connection, 0x8D a keep alive that was not answered

## Next

To let others know that a device is gone: [`ClientWill`](../ClientWill/README.md).
