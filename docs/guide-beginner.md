# Beginner's guide

[日本語](guide-beginner.ja.md) | [README](../README.md) | [Examples](../examples/README.md) | [Advanced guide](guide-advanced.md)

For those who have never used a message queue or MQTT. It starts with what the thing is for, tries it on a PC alone, then sends from a board, receives on a board, and finally makes a board the one in the middle, the broker.

1. [Handing messages to a go-between](#1-handing-messages-to-a-go-between)
2. [What you can do with it](#2-what-you-can-do-with-it)
3. [The words of MQTT](#3-the-words-of-mqtt)
4. [Set up a broker on a PC](#4-set-up-a-broker-on-a-pc)
5. [Send from a board](#5-send-from-a-board)
6. [Receive on a board](#6-receive-on-a-board)
7. [Features, by the problem they solve](#7-features-by-the-problem-they-solve)
8. [Make a board the broker](#8-make-a-board-the-broker)
9. [Let small devices in (MQTT-SN)](#9-let-small-devices-in-mqtt-sn)
10. [Safety](#10-safety)
11. [When it does not work](#11-when-it-does-not-work)

## 1. Handing messages to a go-between

Say you want to show a room's temperature on a display. The obvious way is for the thermometer to send it straight to the display.

```
thermometer ──→ display
```

It works, until it gets in the way:

- To see it on your phone as well, you have to change the thermometer's program and add a destination
- When the display's address changes, nothing arrives
- When the display is off, the thermometer waits or fails

So put a **go-between** in the middle. The thermometer just hands over "the temperature is 21.5". Whoever wants to know has asked the go-between beforehand: "tell me when a temperature comes in".

```
thermometer ──hands over──→ go-between ──passes on──→ display
                                       └─passes on──→ phone
```

Now the thermometer need not know who receives its values, or how many do. Add the phone, remove the display: its program stays the same.

Exchanging messages through a go-between like this is broadly called **messaging**, or using a **message queue**.

### "Queue" and "publish / subscribe"

Strictly speaking there are two forms that look alike.

| Form | One message goes to | It is like |
|---|---|---|
| Queue | **One** of those waiting; it stays in line until handled | Taking a number at a counter |
| Publish / subscribe | **Everyone** who asked for it; usually nothing is kept for the absent | A public announcement, a newspaper subscription |

**MQTT**, used in the rest of this guide, is the second: publish / subscribe. When needed it can do queue-like things too, such as keeping messages for someone who is away or sharing the work among several ([chapter 7](#7-features-by-the-problem-they-solve)).

### How it differs from the web (HTTP)

| | HTTP | MQTT |
|---|---|---|
| How it works | You ask, and get an answer | It comes to you when it happens |
| To learn of a new value | Ask again and again | Just wait |
| Connection | Often made for each request | Kept open |
| Good for | Fetching pages and files | Small values: at once, often, to many |

It is not meant for big files or for looking up past data. An MQTT broker passes messages on; it is not a database.

## 2. What you can do with it

| You want to | The flow |
|---|---|
| Collect temperatures or power use for a display or a graph | sensor → broker → display, logging program |
| Control lights or motors from a phone or a PC | phone → broker → board |
| Tell several devices at once that somebody is there | motion sensor → broker → lights, chime, phone |
| Watch whether devices are alive | when one vanishes, the broker says so |
| Use battery-powered sensors | wake up, send, go back to sleep |
| Bring several sites together | each site's broker → the head office's broker |

Much software and many services speak MQTT, Home Assistant and Node-RED among them. Connect them to the same broker and they work with your own boards.

## 3. The words of MQTT

| Word | Meaning |
|---|---|
| **Broker** | The go-between. Every message passes through it |
| **Client** | Anything that connects to the broker: a board, a program on a PC, a phone |
| **Publish** | To send a message |
| **Subscribe** | To ask to be told when a certain topic comes in |
| **Topic** | The label on a message, with levels separated by `/`: `home/living/temp` |
| **Payload** | The content of a message: text, a number, any bytes |

One client can both send and receive.

### Choosing topics

Topics are not set up in advance. Publish with the name you like, and that is a topic. Going from the general to the particular makes it easy to subscribe to a group.

```
home/living/temp
home/living/humidity
home/kitchen/temp
```

A subscription can use signs that stand for several topics (wildcards).

| Subscription | Covers |
|---|---|
| `home/living/temp` | Just that |
| `home/+/temp` | `home/living/temp` and `home/kitchen/temp` (`+` is any one level) |
| `home/#` | Everything below `home` (`#` can only come last) |

Upper and lower case differ. Do not start a topic with `/`.

## 4. Set up a broker on a PC

First try it on a PC alone, without a board. The broker is **mosquitto**, a widely used one.

```sh
sudo apt install mosquitto mosquitto-clients   # Debian / Ubuntu
brew install mosquitto                          # macOS
```

On Windows, use the installer from the [mosquitto site](https://mosquitto.org/download/).

So that boards can connect later, write a settings file named `tinymq.conf` (without one, only programs on this PC can connect).

```
listener 1883
allow_anonymous true
```

> `allow_anonymous true` lets anyone connect. Use it on a closed network such as your home, and only while trying things out.

Start it, and leave this window open.

```sh
mosquitto -c tinymq.conf -v
```

If it complains that the address is in use, mosquitto was already started when it was installed. On Linux, stop it with `sudo systemctl stop mosquitto` and start again.

### Send and receive within the PC

In another window, run the receiver. It subscribes to everything below `home/`.

```sh
mosquitto_sub -h localhost -t 'home/#' -v
```

Send from yet another window.

```sh
mosquitto_pub -h localhost -t home/living/temp -m 21.5
```

If the receiver shows `home/living/temp 21.5`, it works. Open a second receiver and see the message arrive at both. The sending command does not change. That is publish / subscribe.

These two commands stay useful for checking things once a board is involved.

## 5. Send from a board

### What you need

- One of these boards
  - Wi-Fi: ESP32, ESP32-S3 and others (arduino-esp32 3.x), Raspberry Pi Pico W / Pico 2 W (arduino-pico)
  - Ethernet: ESP32-P4, CH32V307
- The Arduino IDE or Arduino CLI
- The PC from chapter 4, on the same network as the board

### Install TinyMQ

Put it into Arduino's library folder and restart the Arduino IDE.

```sh
cd ~/Arduino/libraries      # on Windows: Documents\Arduino\libraries
git clone https://github.com/tanakamasayuki/TinyMQ
```

"File → Examples → TinyMQ" now has examples in three groups, `Client`, `Broker` and `MqttSn`. Each is short and shows one feature. The same sketch works on different boards.

### The first example

Open "Client → [`ClientPublish`](../examples/Client/ClientPublish/README.md)" and change the three lines at the top to your own.

```cpp
static const char *kWifiSsid = "your-ssid";
static const char *kWifiPass = "your-passphrase";
static const char *kBroker = "192.168.1.10";   // the address of the PC running mosquitto
```

To find the PC's address use `ip addr` on Linux, `ifconfig` on macOS, `ipconfig` on Windows. `localhost` will not do: on the board it means the board itself.

Before uploading, listen on the PC.

```sh
mosquitto_sub -h localhost -t 'tinymq/#' -v
```

Upload it, and a message arrives every 5 seconds.

```
tinymq/count 0
tinymq/count 1
```

### Reading the code

This is all there is about MQTT:

```cpp
NetworkClient net;             // an ordinary TCP connection
TinyMQClient mqtt(net);        // speaks MQTT over it

// in setup()
mqtt.setServer(kBroker, 1883);
mqtt.setClientId("tinymq-publish");   // our name on the broker; must be unique there
mqtt.connect();

// in loop()
mqtt.update();                        // always, and often
mqtt.publish("tinymq/count", text);
```

`update()` takes in what has arrived and tells the broker that we are still here. Without it the broker cuts us off after a while, so do not stop `loop()` for long with something like `delay(10000)`.

`BoardNetwork.h`, which comes with each example, only joins the network. The difference between Wi-Fi and Ethernet is dealt with there.

## 6. Receive on a board

Open [`ClientSubscribe`](../examples/Client/ClientSubscribe/README.md), change the same three lines and upload. When the serial monitor (115200 bps) shows `subscribed`, send from the PC.

```sh
mosquitto_pub -h localhost -t tinymq/hello -m world
mosquitto_pub -h localhost -t tinymq/led -m on
```

```
subscribed
tinymq/hello = world
tinymq/led = on
LED on
```

What should happen on arrival goes into the function given to `onMessage()`.

```cpp
static void onMessage(const tinymq::Message &m, void *)
{
    // m.topic is the topic, m.payload the content, m.payloadLen its length
}
```

The content is a run of bytes without the NUL that ends a C string. Always use it together with its length.

If you have two boards, put `ClientPublish` on one and `ClientSubscribe` on the other. `ClientSubscribe` subscribes to everything below `tinymq/`, so it shows the other board's count. Neither sketch contains the other's address.

## 7. Features, by the problem they solve

Those are the basics. Add the rest one at a time, when you need it.

| Problem | What to use | Example |
|---|---|---|
| It stops for good when the connection breaks | Reconnecting by itself | [`ClientReconnect`](../examples/Client/ClientReconnect/README.md) |
| A message must not get lost | **QoS** 1 / 2: kept until confirmed | [`ClientQos`](../examples/Client/ClientQos/README.md) |
| A display that connects later stays empty until the next value | **Retain**: the last value is remembered | [`ClientRetain`](../examples/Client/ClientRetain/README.md) |
| Nobody notices when a device stops | **Will**: the broker announces it | [`ClientWill`](../examples/Client/ClientWill/README.md) |
| Messages sent while disconnected should arrive too | **Persistent session**: the broker keeps them | [`ClientSession`](../examples/Client/ClientSession/README.md) |
| Strangers should not connect | User name and password | [`ClientAuth`](../examples/Client/ClientAuth/README.md) |
| Nobody on the way should read it | **TLS**: encryption | [`ClientTls`](../examples/Client/ClientTls/README.md) |
| A message needs a unit or an expiry | MQTT 5.0 properties | [`ClientMqtt5`](../examples/Client/ClientMqtt5/README.md) |
| Several devices should share the same work | 5.0 **shared subscriptions**: subscribe to `$share/group name/topic` | [Advanced guide](guide-advanced.md#6-mqtt-50) |

Code for features you do not use is not put into the sketch, so there is no need to avoid them for fear of size.

## 8. Make a board the broker

If you do not want to keep a PC running, a board can be the broker. Change the Wi-Fi settings of [`BrokerBasic`](../examples/Broker/BrokerBasic/README.md), upload it, and it prints its address.

```
TinyMQ BrokerBasic
Broker at 192.168.1.20
```

With this address after `-h`, the commands from chapter 4 work the same.

```sh
mosquitto_sub -h 192.168.1.20 -t 'home/#' -v
mosquitto_pub -h 192.168.1.20 -t home/living/temp -m 21.5
```

Set `kBroker` in the examples of chapters 5 and 6 to this address, and everything runs on boards, without a PC.

The code is short.

```cpp
TinyMQBroker broker;           // the broker itself
TinyMQLwipListener tcp(1883);  // where clients come in

// in setup()
broker.begin();
tcp.begin();
broker.addListener(tcp);       // register the entrance

// in loop()
broker.update();
```

Up to 8 clients can be connected at once by default. Examples for adding to it:

| You want to | Example |
|---|---|
| Send and receive on the broker's own board | [`BrokerLocal`](../examples/Broker/BrokerLocal/README.md) |
| Require passwords and limit topics | [`BrokerAuth`](../examples/Broker/BrokerAuth/README.md) |
| Remember retained messages and more across a restart | [`BrokerPersist`](../examples/Broker/BrokerPersist/README.md) |
| See the number of connections and the memory in use | [`BrokerSys`](../examples/Broker/BrokerSys/README.md) |
| Share some topics with another broker | [`BrokerBridge`](../examples/Broker/BrokerBridge/README.md) |

## 9. Let small devices in (MQTT-SN)

MQTT uses TCP and keeps the connection open. For a microcontroller with little memory, or a device on batteries, that can be too much. **MQTT-SN** is its lighter relative.

| | MQTT | MQTT-SN |
|---|---|---|
| Transport | TCP, always connected | UDP, short packets |
| Topic | The name, every time | A number will do |
| Connection | Needed | Not needed just to send |
| Talks to | The broker | A **gateway**, which translates to MQTT |

A TinyMQ broker can be the gateway too.

1. Write [`BrokerSn`](../examples/Broker/BrokerSn/README.md) to the first board and note its address
2. Set `kGateway` in [`SnPublish`](../examples/MqttSn/SnPublish/README.md) to that address and write it to the second

```cpp
static const IPAddress kGateway(192, 168, 1, 20);
```

The first board's serial port shows `sensors/temperature = 21.5`. On the PC, `mosquitto_sub -h 192.168.1.20 -t '#' -v` receives it as an ordinary MQTT message.

To connect and receive, see [`SnSubscribe`](../examples/MqttSn/SnSubscribe/README.md); to sleep in between, [`SnSleep`](../examples/MqttSn/SnSleep/README.md).

## 10. Safety

To make trying easy, everything so far lets anyone connect and encrypts nothing. For lasting use:

- Do not put the broker where the internet can reach it directly
- Require a user name and password (in mosquitto's settings, or with [`BrokerAuth`](../examples/Broker/BrokerAuth/README.md))
- Passwords travel as plain text. Across a network you do not trust, encrypt with [`ClientTls`](../examples/Client/ClientTls/README.md)
- TinyMQ's broker does not accept TLS, and MQTT-SN has neither encryption nor passwords. Use them on a closed network or inside a [TinyWG](https://github.com/tanakamasayuki/TinyWG) WireGuard tunnel

## 11. When it does not work

First run `mosquitto_sub -h <broker> -t '#' -v` on a PC and see what is really passing through. It tells you whether the sender or the receiver is at fault.

| Symptom | Where to look |
|---|---|
| Nothing after `Address:` | The Wi-Fi name and password. The original ESP32, the ESP32-S3 and the Pico W only join 2.4 GHz Wi-Fi. With Ethernet, the cable |
| `not connected, reason 0x80` | The broker's address; whether the PC's firewall blocks port 1883; whether the settings file has `listener 1883` |
| `not connected, reason 0x86` / `0x87` | User name and password |
| `not connected, reason 0x85` | The client ID is empty or not accepted |
| It connects and is cut off again and again | Another device with the same client ID; whether `loop()` calls `update()` |
| It is sent but does not arrive | The topic's spelling, upper and lower case, a leading `/` |
| Nothing arrives after a reconnect | Whether you subscribe in `onConnect()` rather than in `setup()` |
| Only long messages are missing | Those larger than the receive buffer (1024 bytes by default) are dropped: raise `TINYMQ_MAX_PACKET` |
| MQTT-SN does not arrive | The address in `kGateway`; whether the other board runs `BrokerSn` (`BrokerBasic` does not accept MQTT-SN) |

All reason numbers are in the [API reference](api.md#reason-codes).

## What to read next

- [Examples](../examples/README.md), by feature
- [Advanced guide](guide-advanced.md): tuning memory, choosing a listener, MQTT 5.0, bridges
- [API reference](api.md): every class and method
