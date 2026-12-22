# BrokerTcpServer

[日本語](README.ja.md) | [All examples](../../README.md) | [Beginner's guide](../../../docs/guide-beginner.md)

The same broker as [`BrokerBasic`](../BrokerBasic/README.md), listening through the core's own `WiFiServer`.

## How it works

The other broker examples use `TinyMQLwipListener`, which works directly on lwIP, the TCP/IP stack. For networks without lwIP, such as a W5500, give an Arduino server object to `TinyMQTcpListener` instead.

## What you need

Boards: ESP32 / ESP32-S3 / Pico W / Pico 2 W (Wi-Fi).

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

## In the code

- With the Wi-Fi of an ESP32 or a Pico W, `TinyMQLwipListener` is the better choice: faster, and it does not wait on a slow client. See [choosing a listener](../../../docs/guide-advanced.md#3-choosing-a-listener)
- For a W5500, change the types to `EthernetServer server(1883);` and `TinyMQTcpListener<EthernetServer> tcp(server);` (not tested)
- It is `server.begin()` that opens the port, not the listener

## Next

[`BrokerAuth`](../BrokerAuth/README.md) and the other features work the same with this listener.
