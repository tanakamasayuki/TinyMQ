# BrokerLocal

[English](README.md) | [サンプル一覧](../../README.ja.md) | [初心者ガイド](../../../docs/guide-beginner.ja.md)

ブローカーのボード自身も、`sensors/#` を受け取って表示し、`board/uptime` に起動からの秒数を送ります。

## 仕組み

ブローカーを動かすスケッチは、自分のブローカーの中で、そのまま publish と subscribe ができます。ネットワークを通らないので、`TinyMQClient` も接続も要りません。

## 用意するもの

対応するボード: ESP32 / ESP32-S3 / Pico W / Pico 2 W(Wi-Fi)、ESP32-P4 / CH32V307(Ethernet)。

ボードのほかに、試すためのクライアントが要ります。下の例は PC の `mosquitto_pub` / `mosquitto_sub` を使います。`192.168.1.20` は、シリアルに出たボードのアドレスに読み替えてください。

## 設定

スケッチの先頭にあります。

| 名前 | 内容 |
|---|---|
| `kWifiSsid` / `kWifiPass` | 自分の Wi-Fi(Ethernet のボードでは使わない) |

## 試す

```sh
mosquitto_sub -h 192.168.1.20 -t board/uptime -v
mosquitto_pub -h 192.168.1.20 -t sensors/room -m 22.5
```

1 つ目には 5 秒ごとに `board/uptime 5` などが出て、2 つ目を実行すると、シリアルに `sensors/room = 22.5` と出ます。

## コードの要点

- `broker.subscribe()` / `broker.publish()` / `broker.onMessage()` の使い方は、クライアントと同じです
- 自分が送ったものも、購読に当てはまれば自分に届きます
- `onMessage()` の中から `publish()` してもかまいません

## 次に

集めたものを別のブローカーにも送るなら [`BrokerBridge`](../BrokerBridge/README.ja.md)。
