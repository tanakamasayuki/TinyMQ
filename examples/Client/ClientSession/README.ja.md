# ClientSession

[English](README.md) | [サンプル一覧](../../README.ja.md) | [初心者ガイド](../../../docs/guide-beginner.ja.md)

30 秒ごとに 10 秒間切断します。その間に `tinymq/inbox` へ送られたメッセージを、戻ったときにまとめて受け取ります。

## 仕組み

ふつう、切断すると購読は忘れられ、その間のメッセージも届きません。**永続セッション**にすると、ブローカーが Client ID ごとに購読を覚え、QoS 1 / 2 のメッセージを預かります。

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

`away` と出ている間に送ります。

```sh
mosquitto_pub -h <ブローカー> -t tinymq/inbox -q 1 -m "お留守の間に"
```

```
new session
away
session resumed
tinymq/inbox = お留守の間に
```

## コードの要点

- `setCleanSession(false)` で永続セッションになります。Client ID は毎回同じにします
- 購読も publish も QoS 1 以上にします。QoS 0 は預かってもらえません
- `onConnect()` の 2 番目の引数が真なら、前の購読が残っています
- ブローカーが預かれる量には限りがあります。MQTT 5.0 では `setSessionExpiry()` で保つ時間も指定します

## 次に

ブローカーの再起動でも消えないようにするには [`BrokerPersist`](../../Broker/BrokerPersist/README.ja.md)。
