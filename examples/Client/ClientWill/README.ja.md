# ClientWill

[English](README.md) | [サンプル一覧](../../README.ja.md) | [初心者ガイド](../../../docs/guide-beginner.ja.md)

つながると `tinymq/status` に `online` を出します。ボードの電源を抜くと、代わりにブローカーが `offline` を出します。

## 仕組み

**will**(遺言)は、接続するときにブローカーへ預けておくメッセージです。きちんと切断せずに連絡がなくなると、ブローカーが本人の代わりに送ります。機器の「生きているか」を、ほかの機器が見張らなくて済みます。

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

PC で状態を見ておき、ボードの電源を抜きます。

```sh
mosquitto_sub -h <ブローカー> -t tinymq/status -v
```

```
tinymq/status online
tinymq/status offline     ← 抜いてから 15 秒ほど
```

## コードの要点

- `setWill()` は `connect()` の前に呼びます
- 気づくまでの時間は keepalive の 1.5 倍です。短くすると早く気づきますが、やり取りが増えます
- どちらも retain にしてあるので、後から見た人にもいまの状態がわかります
- `disconnect()` で切ると will は出ません

## 次に

[`ClientReconnect`](../ClientReconnect/README.ja.md) と組み合わせると、戻ったときに `online` に戻ります。
