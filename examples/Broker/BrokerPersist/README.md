# BrokerPersist

[日本語](README.ja.md) | [All examples](../../README.md) | [Beginner's guide](../../../docs/guide-beginner.md)

Saves retained values and persistent sessions to flash, so they survive a restart of the board.

## How it works

What a broker remembers is in RAM and gone with the power. `saveState()` writes it out and `loadState()` reads it back at the start. The sketch chooses where; here it is a file in flash (LittleFS).

## What you need

Boards: ESP32 / ESP32-S3 / Pico W / Pico 2 W (Wi-Fi), ESP32-P4 (Ethernet).

Besides the board you need clients to try it with; below these are `mosquitto_pub` / `mosquitto_sub` on a PC. Replace `192.168.1.20` with the address the board prints. If the board has no room for LittleFS, choose a partition scheme or flash layout with a file system under Tools in the Arduino IDE ("Flash Size" on the Pico W).

## Settings

At the top of the sketch.

| Name | Meaning |
|---|---|
| `kWifiSsid` / `kWifiPass` | Your Wi-Fi (not used on Ethernet boards) |

## Try it

```sh
mosquitto_pub -h 192.168.1.20 -t room/setting -r -m 25
```

After `state saved`, reset the board and see whether the value is still there.

```sh
mosquitto_sub -h 192.168.1.20 -t room/setting -v
```

```
no saved state        <- the first time
state saved
state loaded          <- after the reset
```

## In the code

- Call `loadState()` before clients can connect, that is before opening the listener
- Flash wears a little with every write, so changes are gathered for 2 seconds
- This example saves only when a retained message changes. To keep changes of the sessions too, also call `save()` every few minutes
- On an ESP32 the first start formats the flash, which can take a while

## Next

The client whose messages are kept: [`ClientSession`](../../Client/ClientSession/README.md).
