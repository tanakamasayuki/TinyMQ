# ClientSubscribe

[日本語](README.ja.md) | [All examples](../../README.md) | [Beginner's guide](../../../docs/guide-beginner.md)

Prints everything that arrives on topics starting with `tinymq/`. Sending `on` / `off` to `tinymq/led` switches the board's LED.

## How it works

To **subscribe** is to ask the broker to tell you when a message with a certain topic comes in. `#` stands for everything below, `+` for any one level: `tinymq/#` covers both `tinymq/led` and `tinymq/room/temp`.

## What you need

Boards: ESP32 / ESP32-S3 / Pico W / Pico 2 W (Wi-Fi), ESP32-P4 / CH32V307 / CH32V203RB (Ethernet).

Besides the board you need an MQTT broker: mosquitto on a PC ([how to set it up](../../../docs/guide-beginner.md#4-set-up-a-broker-on-a-pc)) or another board running [`BrokerBasic`](../../Broker/BrokerBasic/README.md).

## Settings

At the top of the sketch.

| Name | Meaning |
|---|---|
| `kWifiSsid` / `kWifiPass` | Your Wi-Fi (not used on Ethernet boards) |
| `kBroker` | The broker's name or address |

## Try it

When it prints `subscribed`, send something from the PC:

```sh
mosquitto_pub -h <broker> -t tinymq/hello -m world
mosquitto_pub -h <broker> -t tinymq/led -m on
```

```
subscribed
tinymq/hello = world
tinymq/led = on
LED on
```

## In the code

- The function given to `onMessage()` is called from inside `update()`. The content (`m.payload`) need not be text and has no terminating NUL, so always use it with its length (`m.payloadLen`)
- The subscription is made in `onConnect()`, so that it is made again after a reconnect
- On some boards the LED is inverted, and some have no `LED_BUILTIN`; the serial output tells you either way

## Next

More on reconnecting: [`ClientReconnect`](../ClientReconnect/README.md). Messages sent while the board is away: [`ClientSession`](../ClientSession/README.md).
