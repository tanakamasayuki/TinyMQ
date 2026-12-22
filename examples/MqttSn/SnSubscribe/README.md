# SnSubscribe

[日本語](README.ja.md) | [All examples](../../README.md) | [Beginner's guide](../../../docs/guide-beginner.md)

Connects to the gateway, publishes `sensors/uptime` with confirmation every 10 seconds, and prints what arrives below `cmd/`.

## How it works

Once connected, MQTT-SN too has any topic name, QoS 0 to 2 and subscriptions. A name is sent once (**registration**); after that both sides use the number the gateway gave it, so packets stay short. Registration is automatic.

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

After `connected`, send something from a PC to the gateway's board:

```sh
mosquitto_pub -h <gateway> -t cmd/led -m on
```

```
connected
cmd/led = on
```

## In the code

- Connecting and confirmed sending wait for the answer. `setRetry(2000, 3)` resends every 2 seconds, 3 times, then gives up; the default is 10 seconds, a long wait when nobody is there
- Do not publish or subscribe inside `onMessage()`, since those wait: make a note and do it in `loop()`
- `m.topic` is `nullptr` when a message comes with a number whose name is not known

## Next

On batteries: [`SnSleep`](../SnSleep/README.md).
