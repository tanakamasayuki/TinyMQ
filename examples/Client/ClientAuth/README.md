# ClientAuth

[日本語](README.ja.md) | [All examples](../../README.md) | [Beginner's guide](../../../docs/guide-beginner.md)

Connects to a broker that asks for a user name and a password, and says why when it is refused.

## How it works

A broker can check who is connecting by user name and password. Any broker in real use should.

## What you need

Boards: ESP32 / ESP32-S3 / Pico W / Pico 2 W (Wi-Fi), ESP32-P4 / CH32V307 / CH32V203RB (Ethernet).

Besides the board you need an MQTT broker with authentication: another board running [`BrokerAuth`](../../Broker/BrokerAuth/README.md), or mosquitto on a PC. For mosquitto, make a password file and name it in the configuration:

```sh
mosquitto_passwd -c -b users.txt user password
```

```
listener 1883
allow_anonymous false
password_file users.txt
```

## Settings

At the top of the sketch.

| Name | Meaning |
|---|---|
| `kWifiSsid` / `kWifiPass` | Your Wi-Fi (not used on Ethernet boards) |
| `kBroker` | The broker's name or address |
| `kUser` / `kPassword` | User name and password |

## Try it

It prints `logged in`, or when they are wrong:

```
refused: check the user name and password
```

## In the code

- Call `setCredentials()` before `connect()`
- `lastReason()` says why the connection was refused
- **The password travels as plain text.** On a network you do not trust, encrypt with [`ClientTls`](../ClientTls/README.md)

## Next

The broker's side is [`BrokerAuth`](../../Broker/BrokerAuth/README.md).
