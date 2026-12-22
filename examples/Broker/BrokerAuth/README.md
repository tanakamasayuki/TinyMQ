# BrokerAuth

[日本語](README.ja.md) | [All examples](../../README.md) | [Beginner's guide](../../../docs/guide-beginner.md)

Checks user names and passwords, and decides which topics each user may use: `admin` anything, `sensor` only publishing below `sensors/`.

## How it works

There are two questions. **Authentication** asks who is connecting; **authorization** asks whether they may publish or subscribe to this topic. A function of the sketch answers each.

## What you need

Boards: ESP32 / ESP32-S3 / Pico W / Pico 2 W (Wi-Fi), ESP32-P4 / CH32V307 (Ethernet).

Besides the board you need clients to try it with; below these are `mosquitto_pub` / `mosquitto_sub` on a PC. Replace `192.168.1.20` with the address the board prints.

## Settings

At the top of the sketch.

| Name | Meaning |
|---|---|
| `kWifiSsid` / `kWifiPass` | Your Wi-Fi (not used on Ethernet boards) |
| in `onAuthenticate()` | User names and passwords. **Do change them** |

## Try it

```sh
mosquitto_sub -h 192.168.1.20 -u admin -P admin-password -t '#' -v
mosquitto_pub -h 192.168.1.20 -u sensor -P sensor-password -t sensors/t -m 20    # arrives
mosquitto_pub -h 192.168.1.20 -u sensor -P sensor-password -t cmd/led -m on      # does not
mosquitto_pub -h 192.168.1.20 -u sensor -P wrong -t sensors/t -m 20              # cannot connect
```

The last one prints `refused a login` on the serial port.

## In the code

- A forbidden publish from a 3.1.1 client is no error: the broker drops it. A 5.0 client is told the reason
- Names and passwords come as `Bytes`; compare them with `equals()`
- Passwords travel unencrypted. This broker does not accept TLS, so use it on a closed network or inside a [TinyWG](https://github.com/tanakamasayuki/TinyWG) tunnel

## Next

The connecting side is [`ClientAuth`](../../Client/ClientAuth/README.md).
