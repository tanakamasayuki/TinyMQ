# BrokerSys

[日本語](README.ja.md) | [All examples](../../README.md) | [Beginner's guide](../../../docs/guide-beginner.md)

Prints the broker's connections and memory use every 10 seconds, and publishes the same below `$SYS/broker/...`, where a PC elsewhere can see it.

## How it works

Topics starting with `$SYS` are where a broker reports on itself. The names follow mosquitto, so the same monitoring tools work. A subscription to `#` does not include them.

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
mosquitto_sub -h 192.168.1.20 -t '$SYS/#' -v
```

```
clients 1, subscriptions 1, retained 11, pool 1240/16384, dropped 0
```

## In the code

- When `dropped` grows, a queue or the pool is too small: raise `TINYMQ_BROKER_MAX_QUEUED` or `TINYMQ_BROKER_POOL_BYTES` ([settings](../../../docs/guide-advanced.md#2-memory-and-configuration))
- Without a call to `setSysInterval()` there is no `$SYS`, and its code is not in the sketch
- `$SYS` takes 11 of the places for retained messages

## Next

[Diagnostics in the advanced guide](../../../docs/guide-advanced.md#11-diagnosis) lists what else you can look at.
