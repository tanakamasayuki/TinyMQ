# TinyMQ

[日本語](README.ja.md)

A library for using **MQTT** on Arduino boards. MQTT is a light protocol with which devices exchange short messages.

The sender only puts a **topic** (a label such as "living room temperature") on a message, and a receiver only registers the topics it wants. A **broker** in between hands each message to everyone who registered. Nobody needs to know the others' addresses, or how many of them there are.

```
thermometer board ── "home/living/temp" 21.5 ──▶ broker ──▶ phone
                                                   ├──▶ PC that keeps a log
                                                   └──▶ air conditioner board
```

TinyMQ includes both the side that sends and receives (the **client**) and the side that hands out (the **broker**). Connect to a broker on a PC or in the cloud, or make a board the broker and keep everything inside your LAN.

**New to this? Start with the [beginner's guide](docs/guide-beginner.md).** It explains from "what is a message queue" and "what can I do with it", and you can try it on a PC alone, without a board.

## Which part to use

| What you want | Use | First example |
|---|---|---|
| Send values to a broker, receive commands | `TinyMQClient` | [`ClientPublish`](examples/Client/ClientPublish/README.md), [`ClientSubscribe`](examples/Client/ClientSubscribe/README.md) |
| Make a board the broker | `TinyMQBroker` | [`BrokerBasic`](examples/Broker/BrokerBasic/README.md) |
| Connect the board's broker to an upstream broker | `TinyMQBridge` | [`BrokerBridge`](examples/Broker/BrokerBridge/README.md) |
| Send over UDP from a small device for which TCP is too heavy (MQTT-SN) | `TinyMQClientSn` | [`SnPublish`](examples/MqttSn/SnPublish/README.md) |
| Let those MQTT-SN devices into the board's broker | `TinyMQSnListener` | [`BrokerSn`](examples/Broker/BrokerSn/README.md) |

## Features

- **Client**: MQTT 3.1.1 / 5.0 over any Arduino `Client`, so Wi-Fi and Ethernet both work. Pass a `Client` with TLS for encryption
- **Broker**: MQTT 3.1 / 3.1.1 / 5.0. QoS 0 / 1 / 2, retain, will, persistent sessions, shared subscriptions, authentication and authorization, `$SYS`, saving and restoring. The sketch itself can publish and subscribe too
- **MQTT-SN 1.2**: the gateway is built into the broker and shares its topics with the TCP clients
- **Only what you use**: there is one `#include`, but the code of classes and features you do not use is not linked ([footprint](#footprint-added-to-a-sketch-with-the-same-features))
- **Portable**: the protocol code (the `tinymq::` namespace) depends on neither lwIP nor the Arduino API. It is tested automatically against mosquitto and paho-mqtt

MQTT-SN has neither encryption nor authentication. Between distant places, use it inside a tunnel such as [TinyWG](https://github.com/tanakamasayuki/TinyWG).

## Documentation

- [Beginner's guide](docs/guide-beginner.md): from what a message queue is and what it is good for, through a trial on a PC alone, to sending and receiving on a board and making a board the broker
- [Examples](examples/README.md): a short sketch per feature, each with its explanation
- [Advanced guide](docs/guide-advanced.md): structure, memory and configuration, choosing a listener, QoS and sessions, MQTT 5.0, MQTT-SN, bridges, persistence, authentication and authorization, execution model
- [API reference](docs/api.md): every public class and method
- [Specification](SPEC.md): design and measurements
- [Tests](tests/README.md): the test suites and how to run them

## Examples

There is one example per feature, not per board. Each has a README with how it works and how to try it.

- **Client**: publish, subscribe, reconnect, QoS, retain, will, session, authentication, TLS, MQTT 5.0
- **Broker**: the basics, the sketch's own messages, authentication and authorization, `$SYS`, saving, a bridge, MQTT-SN, networks without lwIP
- **MqttSn**: sending without a connection, sending and receiving, sleeping

Pick one from the [list of examples](examples/README.md).

## Status

| Core | Client | Broker | MQTT-SN | Verified |
|---|---|---|---|---|
| ESP32 / ESP32-S3 (arduino-esp32 3.3) | yes | yes (`TinyMQLwipListener` / `TinyMQTcpListener`) | gateway / client | on board (all interop tests over Wi-Fi) |
| RP2040 / RP2350 (arduino-pico 6.3, Pico W / Pico 2 W) | yes | yes (no `TinyMQLwipListener` in FreeRTOS mode) | gateway / client | build only |
| CH32V307 (ArduinoCore-CH32RV 0.36, Ethernet, RAM split at 128 KB) | yes | yes (`TinyMQLwipListener`, smaller defaults) | gateway / client | on board (interop tests and examples over Ethernet) |
| lang-ship:host (tests on a PC) | yes | yes (`TinyMQTcpListener`) | gateway / client | interop-tested against mosquitto / paho-mqtt |

On any core with `Client` / `UDP`, the client should run as a rule (Ethernet libraries such as W5500 included).

### Footprint (added to a sketch with the same features)

| | ESP32 flash | ESP32 RAM | CH32V307 flash | CH32V307 RAM |
|---|---|---|---|---|
| `TinyMQClient` | +8.6 | +4.6 | +8.4 | +4.6 |
| `TinyMQClient`, using MQTT 5.0 | +10.3 | +4.6 | +9.8 | +4.6 |
| `TinyMQBroker` (TCP only) | +22.0 | +37.3 | +17.5 | +21.7 |
| `TinyMQBroker` + `TinyMQSnListener` | +36.5 | +47.4 | +27.9 | +28.9 |
| `TinyMQBroker` + `TinyMQBridge` | +31.1 | +44.4 | +26.2 | +28.8 |
| `TinyMQClientSn` (connected, both ways) | +7.8 | +1.2 | +4.5 | +1.2 |
| `TinyMQClientSn` (QoS −1 send only) | +4.6 | +1.2 | +1.0 | +1.2 |

Default configuration, in KB; RAM is the static part (ESP32 with core 3.3.13, CH32V307 with core 0.36.0, whose defaults are smaller). `python3 tests/tools/size_report.py` measures it again.

The broker's RAM is mostly the receive buffer per connection (default 8 × 1 KB), the send queue per session, and the message pool (default 16 KB). No dynamic allocation (one setting allocates the pool once in `begin()`).

## Usage (client)

```cpp
#include <WiFi.h>
#include <TinyMQ.h>

WiFiClient net;
TinyMQClient mqtt(net);

void onMessage(const tinymq::Message &m, void *)
{
    Serial.printf("%s: %.*s\n", m.topic, (int)m.payloadLen, (const char *)m.payload);
}

void setup()
{
    // ... join Wi-Fi
    mqtt.setServer(IPAddress(192, 168, 1, 10), 1883);
    mqtt.setClientId("esp32-1");
    mqtt.onMessage(onMessage);
    mqtt.connect();
    mqtt.subscribe("cmd/#", 1);
}

void loop()
{
    mqtt.update();
    // mqtt.publish("sensors/t", "21.5", 1);
}
```

## Usage (broker)

```cpp
#include <WiFi.h>
#include <WiFiUdp.h>
#include <TinyMQ.h>

TinyMQBroker broker;
TinyMQLwipListener tcp(1883);   // MQTT 3.1.1 / 5.0
WiFiUDP udp;
TinyMQSnListener sn(udp);       // MQTT-SN 1.2

void setup()
{
    // ... join Wi-Fi
    broker.begin();
    tcp.begin();
    udp.begin(1884);
    broker.addListener(tcp);
    broker.addListener(sn);
}

void loop()
{
    broker.update();
}
```

With `broker.subscribe()` / `broker.publish()`, the sketch itself can subscribe and publish inside the broker.

## Usage (MQTT-SN client)

```cpp
NetworkUDP udp;                 // WiFiUDP on an ESP32
TinyMQClientSn sn(udp);

void setup()
{
    // ... connect to the network
    udp.begin(0);
    sn.setGateway(IPAddress(192, 168, 1, 20), 1884);
    sn.publishPredefined(1, "21.5");      // QoS -1: can be sent without connecting
    sn.connect("ch32-1");                 // once connected, subscriptions and QoS 1 / 2 are available too
    sn.subscribe("cmd/#", 1);
}

void loop()
{
    sn.update();
}
```

## Build-time configuration

Override with `-D` (`src/tinymq/mq_config.h`). The main ones:

| Macro | Default | |
|---|---|---|
| `TINYMQ_MAX_PACKET` | 1024 | largest packet accepted (the client's buffer) |
| `TINYMQ_BROKER_MAX_CLIENTS` | 8 | concurrent connections to the broker (TCP and MQTT-SN combined) |
| `TINYMQ_BROKER_MAX_SESSIONS` | 16 | sessions kept (including disconnected persistent sessions) |
| `TINYMQ_BROKER_POOL_BYTES` | 16384 | message pool; 0 allocates it in `begin()` |
| `TINYMQ_ENABLE_MQTT5` | 1 | the broker accepts 5.0 |
| `TINYMQ_ENABLE_QOS2_DELIVERY` | 1 | QoS 2 delivery from the broker to subscribers |
| `TINYMQ_SN_CLIENT_LEVEL` | 2 | feature level of the MQTT-SN client (0 / 1 / 2) |

Every setting is in the [advanced guide](docs/guide-advanced.md).

## Limitations

- IPv4 only (MQTT-SN gateway / client)
- TLS on the broker side, MQTT over WebSocket and MQTT-SN 2.0 are out of scope
- While upstream is down, the bridge keeps QoS 1 / 2 messages up to `TINYMQ_BRIDGE_QUEUE_BYTES` (2 KB by default); a restart loses them
- In arduino-pico's FreeRTOS mode, `TinyMQLwipListener` cannot be used (use `TinyMQTcpListener`)

## License

MIT. No third-party code is included. The protocols are implemented from the public OASIS specifications (MQTT 3.1.1, MQTT 5.0, MQTT-SN 1.2).
