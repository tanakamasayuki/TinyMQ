# BrokerBasic

[English](README.md) | [サンプル一覧](../../README.ja.md) | [初心者ガイド](../../../docs/guide-beginner.ja.md)

ボードを MQTT のブローカーにします。PC やサーバーがなくても、機器どうしがメッセージをやり取りできます。

## 仕組み

**ブローカー**は、メッセージの仲立ちをする役です。クライアントはブローカーにだけつなぎ、ブローカーが、届いたメッセージをそのトピックの購読者へ配ります。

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
mosquitto_sub -h 192.168.1.20 -t '#' -v                    # 端末 1
mosquitto_pub -h 192.168.1.20 -t room/temp -m 21.5        # 端末 2
```

端末 1 に `room/temp 21.5` と出ます。シリアルには、つないだ相手の Client ID が出ます。

```
TinyMQ BrokerBasic
Broker at 192.168.1.20
in:  auto-1234
out: auto-1234
```

## コードの要点

- `TinyMQBroker` が本体、`TinyMQLwipListener` が TCP の受け口です。受け口を `addListener()` で登録して使います
- 同時につなげるのは、既定で 8 台までです
- **このままでは誰でもつなげます。** 閉じたネットワークで試し、実際に使うときは [`BrokerAuth`](../BrokerAuth/README.ja.md) を見てください
- ブローカーのアドレスは変わらない方が便利です。ルーターで、ボードのアドレスを固定しておきます

## 次に

スケッチ自身も参加する [`BrokerLocal`](../BrokerLocal/README.ja.md)、小さな機器も受け入れる [`BrokerSn`](../BrokerSn/README.ja.md)。
