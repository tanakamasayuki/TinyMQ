# BrokerSn

[English](README.md) | [サンプル一覧](../../README.ja.md) | [初心者ガイド](../../../docs/guide-beginner.ja.md)

ふつうの MQTT(TCP、1883 番)と MQTT-SN(UDP、1884 番)の両方を受け付け、届いたものをすべて表示します。

## 仕組み

**MQTT-SN** は、小さな機器のための MQTT です。UDP の短いパケットを使い、長いトピック名の代わりに番号を送ります。このサンプルの**ゲートウェイ**がそれを読み替えるので、MQTT-SN の機器も MQTT のクライアントも、同じトピックでやり取りできます。

## 用意するもの

対応するボード: ESP32 / ESP32-S3 / Pico W / Pico 2 W(Wi-Fi)、ESP32-P4 / CH32V307(Ethernet)。

ボードのほかに、MQTT-SN の機器が要ります。別のボードに [`SnPublish`](../../MqttSn/SnPublish/README.ja.md) を書き込んでください。`192.168.1.20` は、シリアルに出たボードのアドレスに読み替えてください。

## 設定

スケッチの先頭にあります。

| 名前 | 内容 |
|---|---|
| `kWifiSsid` / `kWifiPass` | 自分の Wi-Fi(Ethernet のボードでは使わない) |

## 試す

`SnPublish` を動かすと、シリアルにこう出ます。

```
Broker at 192.168.1.20
sensors/temperature = 21.5
up = 15
```

ふつうの MQTT のクライアントにも、同じものが届きます。

```sh
mosquitto_sub -h 192.168.1.20 -t '#' -v
```

## コードの要点

- `TinyMQSnListener` を足すだけで、受け口が 1 つ増えます。使わなければ、そのコードは入りません
- `addPredefinedTopic(1, ...)` で番号とトピックの対応を決めておくと、機器は接続せずに送れます
- **MQTT-SN には、暗号もパスワードもありません。** 閉じたネットワークか、[TinyWG](https://github.com/tanakamasayuki/TinyWG) のトンネルの中で使ってください

## 次に

機器の側は [`SnPublish`](../../MqttSn/SnPublish/README.ja.md)、[`SnSubscribe`](../../MqttSn/SnSubscribe/README.ja.md)、[`SnSleep`](../../MqttSn/SnSleep/README.ja.md)。
