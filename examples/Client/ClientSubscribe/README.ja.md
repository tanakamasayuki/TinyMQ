# ClientSubscribe

[English](README.md) | [サンプル一覧](../../README.ja.md) | [初心者ガイド](../../../docs/guide-beginner.ja.md)

`tinymq/` で始まるトピックに届いたものをすべて表示します。`tinymq/led` に `on` / `off` を送ると、ボードの LED が切り替わります。

## 仕組み

**subscribe**(購読)は「このトピックのメッセージが来たら知らせて」とブローカーに頼んでおくことです。`#` は「それより下すべて」、`+` は「1 階層なら何でも」を表します。`tinymq/#` は `tinymq/led` にも `tinymq/room/temp` にも当てはまります。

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

`subscribed` と出たら、PC から送ります。

```sh
mosquitto_pub -h <ブローカー> -t tinymq/hello -m world
mosquitto_pub -h <ブローカー> -t tinymq/led -m on
```

```
subscribed
tinymq/hello = world
tinymq/led = on
LED on
```

## コードの要点

- `onMessage()` に渡した関数が、`update()` の中から呼ばれます。中身(`m.payload`)は文字列とは限らず、終端の NUL もないので、長さ(`m.payloadLen`)と一緒に使います
- 購読は `onConnect()` の中でします。つなぎ直したときにも、もう一度購読するためです
- LED の点き方が逆のボードや、`LED_BUILTIN` のないボードもあります。シリアルの表示で確かめてください

## 次に

つなぎ直しの詳しい話は [`ClientReconnect`](../ClientReconnect/README.ja.md)、ボードがいない間のメッセージは [`ClientSession`](../ClientSession/README.ja.md)。
