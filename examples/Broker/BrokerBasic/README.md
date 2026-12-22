# BrokerBasic

[日本語](README.ja.md) | [All examples](../../README.md) | [Beginner's guide](../../../docs/guide-beginner.md)

Turns the board into an MQTT broker, so that devices can exchange messages without a PC or a server.

## How it works

The **broker** is the go-between. Clients connect only to it, and it passes each message on to those who subscribed to its topic.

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
mosquitto_sub -h 192.168.1.20 -t '#' -v                    # terminal 1
mosquitto_pub -h 192.168.1.20 -t room/temp -m 21.5        # terminal 2
```

Terminal 1 shows `room/temp 21.5`. The serial port shows the client IDs coming and going:

```
TinyMQ BrokerBasic
Broker at 192.168.1.20
in:  auto-1234
out: auto-1234
```

## In the code

- `TinyMQBroker` is the broker, `TinyMQLwipListener` the entrance for TCP. Entrances are registered with `addListener()`
- By default up to 8 clients can be connected at once
- **Like this, anyone can connect.** Try it on a closed network, and see [`BrokerAuth`](../BrokerAuth/README.md) for real use
- A broker's address had better not change: give the board a fixed one in your router

## Next

[`BrokerLocal`](../BrokerLocal/README.md) lets the sketch take part; [`BrokerSn`](../BrokerSn/README.md) lets small devices in.
