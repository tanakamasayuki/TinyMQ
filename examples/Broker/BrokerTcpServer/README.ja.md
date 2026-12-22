# BrokerTcpServer

[English](README.md) | [サンプル一覧](../../README.ja.md) | [初心者ガイド](../../../docs/guide-beginner.ja.md)

[`BrokerBasic`](../BrokerBasic/README.ja.md) と同じブローカーを、コアに付属の `WiFiServer` で受け付けます。

## 仕組み

ほかのブローカーのサンプルが使う `TinyMQLwipListener` は、lwIP という TCP/IP の部品を直接使います。W5500 のように lwIP を使わないネットワークでは、Arduino のサーバーのクラスを `TinyMQTcpListener` に渡します。

## 用意するもの

対応するボード: ESP32 / ESP32-S3 / Pico W / Pico 2 W(Wi-Fi)。

ボードのほかに、試すためのクライアントが要ります。下の例は PC の `mosquitto_pub` / `mosquitto_sub` を使います。`192.168.1.20` は、シリアルに出たボードのアドレスに読み替えてください。

## 設定

スケッチの先頭にあります。

| 名前 | 内容 |
|---|---|
| `kWifiSsid` / `kWifiPass` | 自分の Wi-Fi(Ethernet のボードでは使わない) |

## 試す

```sh
mosquitto_sub -h 192.168.1.20 -t '#' -v                    # 端末 1
mosquitto_pub -h 192.168.1.20 -t room/temp -m 21.5        # 端末 2
```

## コードの要点

- ESP32 や Pico W の Wi-Fi なら、速くて途中で待たされない `TinyMQLwipListener` の方が向いています。違いは[受け口の選び方](../../../docs/guide-advanced.ja.md#3-受け口の選び方)にあります
- W5500 なら `EthernetServer server(1883);` と `TinyMQTcpListener<EthernetServer> tcp(server);` のように、型を替えます(未確認)
- 開くのは受け口ではなく、`server.begin()` の方です

## 次に

[`BrokerAuth`](../BrokerAuth/README.ja.md) などのほかの機能も、受け口を替えるだけで同じように使えます。
