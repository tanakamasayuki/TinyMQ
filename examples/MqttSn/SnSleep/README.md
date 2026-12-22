# SnSleep

[日本語](README.ja.md) | [All examples](../../README.md) | [Beginner's guide](../../../docs/guide-beginner.md)

Sends a value, sleeps, and 10 seconds later collects the messages that came in meanwhile.

## How it works

A battery-powered device cannot listen all the time. In MQTT-SN it says "I will ask within 30 seconds" and goes quiet; the gateway **keeps** its messages and hands them over when the device wakes up and asks.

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

While it is `asleep`, send something from a PC to the gateway's board:

```sh
mosquitto_pub -h <gateway> -t cmd/x -m hello
```

```
connected
asleep
checking
cmd/x = hello
```

## In the code

- Call `checkMessages()` within the time given to `sleep(30)`; after that the gateway takes the device for gone
- After `checkMessages()` the device still counts as asleep. To send, wake up with `connect()`
- The example only waits and does not save power: at the `delay()`, turn the radio off or use light sleep. Deep sleep loses the RAM, so the sketch starts from the beginning

## Next

If sending is all you need, [`SnPublish`](../SnPublish/README.md) is simpler.
