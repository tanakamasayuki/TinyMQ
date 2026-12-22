# Examples

[日本語](README.ja.md) | [README](../README.md) | [Beginner's guide](../docs/guide-beginner.md)

Each example shows one feature. They are not divided by board: the same sketch runs on boards with Wi-Fi and with Ethernet. Each has a README with how it works, what you need and how to try it.

If this is new to you, take `ClientPublish`, then `ClientSubscribe`, then `BrokerBasic`.

## Client: connect to a broker

| Example | Shows how to |
|---|---|
| [`ClientPublish`](Client/ClientPublish/README.md) | Send a message |
| [`ClientSubscribe`](Client/ClientSubscribe/README.md) | Receive messages and switch an LED |
| [`ClientReconnect`](Client/ClientReconnect/README.md) | Connect again by itself after a break |
| [`ClientQos`](Client/ClientQos/README.md) | Resend until confirmed (QoS 0 / 1 / 2) |
| [`ClientRetain`](Client/ClientRetain/README.md) | Hand the last value to those who come later |
| [`ClientWill`](Client/ClientWill/README.md) | Have the broker announce that you vanished |
| [`ClientSession`](Client/ClientSession/README.md) | Have messages kept while you are away |
| [`ClientAuth`](Client/ClientAuth/README.md) | Connect with a user name and password |
| [`ClientTls`](Client/ClientTls/README.md) | Encrypt with TLS |
| [`ClientMqtt5`](Client/ClientMqtt5/README.md) | Attach information and an expiry with MQTT 5.0 |

## Broker: make the board a broker

| Example | Shows how to |
|---|---|
| [`BrokerBasic`](Broker/BrokerBasic/README.md) | Pass messages between clients |
| [`BrokerLocal`](Broker/BrokerLocal/README.md) | Send and receive in the sketch itself |
| [`BrokerAuth`](Broker/BrokerAuth/README.md) | Set up users and the topics they may use |
| [`BrokerSys`](Broker/BrokerSys/README.md) | See connections and memory use (`$SYS`) |
| [`BrokerPersist`](Broker/BrokerPersist/README.md) | Remember across a restart |
| [`BrokerBridge`](Broker/BrokerBridge/README.md) | Connect to a broker upstream |
| [`BrokerSn`](Broker/BrokerSn/README.md) | Let small MQTT-SN devices in |
| [`BrokerTcpServer`](Broker/BrokerTcpServer/README.md) | Listen on a network without lwIP |

## MqttSn: send from small devices

The other end is `BrokerSn`.

| Example | Shows how to |
|---|---|
| [`SnPublish`](MqttSn/SnPublish/README.md) | Send without connecting (QoS −1) |
| [`SnSubscribe`](MqttSn/SnSubscribe/README.md) | Connect, send and receive |
| [`SnSleep`](MqttSn/SnSleep/README.md) | Have messages kept while asleep |

## Common to all

- The settings are at the top of each sketch
- `BoardNetwork.h` only joins the network and is the same in every example. If your sketch already does that, you do not need it
- With the Arduino CLI, pick the board by a profile of `sketch.yaml`, for example `arduino-cli compile --profile picow examples/Client/ClientPublish`
- On the CH32V307, give the RAM 128 KB by the board menu (Flash / RAM split 192K / 128K); the profiles do it already. On CH32V the broker's tables are smaller by default ([advanced guide](../docs/guide-advanced.md#2-memory-and-configuration)). The CH32V203RB has too little RAM for a broker, so it has profiles for the Client and MqttSn examples only
