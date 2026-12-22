# BrokerBridge

[日本語](README.ja.md) | [All examples](../../README.md) | [Beginner's guide](../../../docs/guide-beginner.md)

Connects this board's broker with another one upstream: topics below `sensors/` go up, those below `cmd/` come down.

## How it works

A **bridge** passes chosen topics between two brokers. The devices on site only connect to this board, and go on talking to each other when the line upstream is down.

## What you need

Boards: ESP32 / ESP32-S3 / Pico W / Pico 2 W (Wi-Fi), ESP32-P4 / CH32V307 (Ethernet).

Besides the board you need an MQTT broker as the upstream (mosquitto on a PC, say) and clients to try it with. Replace `192.168.1.20` with the address the board prints.

## Settings

At the top of the sketch.

| Name | Meaning |
|---|---|
| `kWifiSsid` / `kWifiPass` | Your Wi-Fi (not used on Ethernet boards) |
| `kUpstream` | The upstream broker's name or address |

## Try it

After `upstream up`:

```sh
mosquitto_sub -h <upstream> -t 'site1/#' -v                # watch upstream
mosquitto_pub -h 192.168.1.20 -t sensors/t -m 21           # upstream: site1/sensors/t 21

mosquitto_sub -h 192.168.1.20 -t 'cmd/#' -v                # watch the board
mosquitto_pub -h <upstream> -t site1/cmd/led -m on         # the board: cmd/led on
```

## In the code

- `addTopic()` takes the topic, the direction (`kOut` / `kIn` / `kBoth`), the QoS, a prefix for this side and one for upstream. With `site1/`, several sites stay apart upstream
- QoS 1 / 2 messages are kept, up to 2 KB, while upstream is down, and sent when it is back
- For an upstream with TLS or authentication, use `WiFiClientSecure` instead of `NetworkClient` and call `bridge.client().setCredentials()`

## Next

What to watch out for with both directions (`kBoth`) is in the [advanced guide](../../../docs/guide-advanced.md#8-bridge).
