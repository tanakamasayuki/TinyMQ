# ClientReconnect

[English](README.md) | [サンプル一覧](../../README.ja.md) | [初心者ガイド](../../../docs/guide-beginner.ja.md)

ブローカーとの接続が切れたら、理由を表示して、自動でつなぎ直します。置きっぱなしにする機器には、この形が必要です。

## 仕組み

Wi-Fi の乱れやブローカーの再起動で、接続はいつか必ず切れます。クライアントは、やり取りがない間も小さな確認(**keepalive**)を送り、返事がなければ切れたと判断します。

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

`connected` と出たら、ブローカーを止めて、もう一度動かします。

```
connected
disconnected, reason 0x80
connected
```

## コードの要点

- `setReconnectInterval(5000)` で、`update()` が 5 秒ごとにつなぎ直します。既定の 0 では、つなぎ直しません
- `connectAsync()` は、`connect()` と違ってブローカーの返事を待ちません。ただし、TCP の接続そのものは、相手がいないとコアの時間切れまで待つことがあります
- 新しいセッションには購読がないので、`onConnect()` の中で購読します。`setup()` に書くと、つなぎ直した後に届かなくなります
- `reason` の意味は[理由コード](../../../docs/api.ja.md#理由コード)にあります。0x80 は通信が切れた、0x8D は keepalive の返事がなかったことを表します

## 次に

消えたことを周りに知らせるには [`ClientWill`](../ClientWill/README.ja.md)。
