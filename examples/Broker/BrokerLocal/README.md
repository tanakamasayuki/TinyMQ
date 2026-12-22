# BrokerLocal

[日本語](README.ja.md) | [All examples](../../README.md) | [Beginner's guide](../../../docs/guide-beginner.md)

The broker's own board takes part: it prints what comes in on `sensors/#` and publishes the seconds since it started to `board/uptime`.

## How it works

The sketch that runs a broker can publish and subscribe right inside it. Nothing goes over the network, so no `TinyMQClient` and no connection are needed.

## What you need

Boards: ESP32 / ESP32-S3 / Pico W / Pico 2 W (Wi-Fi), ESP32-P4 / CH32V307 (Ethernet).

Besides the board you need clients to try it with; below these are `mosquitto_pub` / `mosquitto_sub` on a PC. Replace `192.168.1.20` with the address the board prints.

## Settings

At the top of the sketch.

| Name | Meaning |
|---|---|
| `kWifiSsid` / `kWifiPass` | Your Wi-Fi (not used on Ethernet boards) |

## Try it

```sh
mosquitto_sub -h 192.168.1.20 -t board/uptime -v
mosquitto_pub -h 192.168.1.20 -t sensors/room -m 22.5
```

The first shows `board/uptime 5` and so on every 5 seconds; the second makes `sensors/room = 22.5` appear on the serial port.

## In the code

- `broker.subscribe()` / `broker.publish()` / `broker.onMessage()` work like the client's
- What the sketch publishes comes back to it if it subscribed to it
- Publishing from inside `onMessage()` is fine

## Next

To pass what is collected on to another broker: [`BrokerBridge`](../BrokerBridge/README.md).
