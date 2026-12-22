# ClientQos

[English](README.md) | [サンプル一覧](../../README.ja.md) | [初心者ガイド](../../../docs/guide-beginner.ja.md)

同じメッセージを QoS 0、1、2 で順に送り、ブローカーの確認が来たら表示します。

## 仕組み

**QoS** は、どこまで確実に届けるかの約束です。

| QoS | 約束 | 向いているもの |
|---|---|---|
| 0 | 送りっぱなし。届かないこともある | 何度も送る温度など |
| 1 | 確認が来るまで控えを持つ。2 回届くことがある | ほとんどの用途 |
| 2 | ちょうど 1 回届ける。やり取りが 2 往復になる | 2 回届くと困るもの |

QoS は「送る側とブローカー」「ブローカーと受け取る側」で別々に決まります。受け取る側が QoS 0 で購読していれば、最後の区間は QoS 0 です。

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

```
QoS 0 sent, id 0
QoS 1 sent, id 1
confirmed 1
QoS 2 sent, id 2
confirmed 2
```

受け取る側の QoS は `mosquitto_sub -h <ブローカー> -t tinymq/qos -q 2 -F '%q %p'` で見られます。

## コードの要点

- `publish()` は、QoS 1 / 2 ではパケットの番号を返します。`onPublished()` に同じ番号が来たら、ブローカーが受け取っています
- 確認待ちのメッセージは、クライアントがメモリに控えます(既定で 8 件、2048 バイトまで)。一杯なら `publish()` は −1 を返します
- 控えたメッセージは、永続セッション([`ClientSession`](../ClientSession/README.ja.md))でつなぎ直したときに送り直します

## 次に

[`ClientRetain`](../ClientRetain/README.ja.md) は、最後の値を後から来た相手にも渡す方法です。
