# ClientPublish

[English](README.md) | [サンプル一覧](../../README.ja.md) | [初心者ガイド](../../../docs/guide-beginner.ja.md)

5 秒ごとに数を 1 つ、トピック `tinymq/count` でブローカーへ送ります。いちばん簡単なクライアントで、最初に動かすのに向いています。

## 仕組み

**publish** は、メッセージに**トピック**(宛名のような名前)を付けてブローカーに渡すことです。誰が受け取るかを、送る側は知りません。受け取る人がいなくてもエラーにはなりません。

## 用意するもの

対応するボード: ESP32 / ESP32-S3 / Pico W / Pico 2 W(Wi-Fi)、ESP32-P4 / CH32V307 / CH32V203RB(Ethernet)。

ボードのほかに、MQTT ブローカーが要ります。PC の mosquitto([用意のしかた](../../../docs/guide-beginner.ja.md#4-pc-にブローカーを用意する))か、[`BrokerBasic`](../../Broker/BrokerBasic/README.ja.md) を書き込んだ別のボードを使います。

## 設定

スケッチの先頭にあります。

| 名前 | 内容 |
|---|---|
| `kWifiSsid` / `kWifiPass` | 自分の Wi-Fi(Ethernet のボードでは使わない) |
| `kBroker` | ブローカーの名前かアドレス |

## 試す

PC で、このトピックを待ち受けておきます。

```sh
mosquitto_sub -h <ブローカー> -t tinymq/count -v
```

5 秒ごとに `tinymq/count 0`、`tinymq/count 1` と出ます。シリアル(115200 bps)はこうなります。

```
TinyMQ ClientPublish
Address: 192.168.1.50
sent 0
sent 1
```

## コードの要点

- `mqtt.update()` は `loop()` で必ず、何度も呼びます。受信も、つながりの維持も、この中でします。`loop()` に長い `delay()` を入れないでください
- Client ID(`setClientId()`)は、ブローカーの中で重ならない名前にします。同じ名前の機器がつなぐと、先の方が切られます
- `not connected, reason 0x80` と出たら、ブローカーに届いていません。アドレスと、PC のファイアウォールを確かめます

## 次に

受け取る側は [`ClientSubscribe`](../ClientSubscribe/README.ja.md)、確実に届けるには [`ClientQos`](../ClientQos/README.ja.md)。
