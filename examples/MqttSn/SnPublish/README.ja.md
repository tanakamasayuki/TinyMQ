# SnPublish

[English](README.md) | [サンプル一覧](../../README.ja.md) | [初心者ガイド](../../../docs/guide-beginner.ja.md)

5 秒ごとに値を 2 つ、接続もせずに UDP のパケットで送ります。TinyMQ でいちばん小さく済む使い方です。

## 仕組み

MQTT-SN には、接続なしで送るだけの **QoS −1** があります。長いトピック名は使えず、ゲートウェイと決めておいた**番号**か、ちょうど **2 文字の名前**で送ります。届いたかどうかはわかりません。

## 用意するもの

対応するボード: ESP32 / ESP32-S3 / Pico W / Pico 2 W(Wi-Fi)、ESP32-P4 / CH32V307 / CH32V203RB(Ethernet)。

ボードのほかに、MQTT-SN のゲートウェイが要ります。別のボードに [`BrokerSn`](../../Broker/BrokerSn/README.ja.md) を書き込んでください。届いたものは、`BrokerSn` のシリアルで見られます。

## 設定

スケッチの先頭にあります。

| 名前 | 内容 |
|---|---|
| `kWifiSsid` / `kWifiPass` | 自分の Wi-Fi(Ethernet のボードでは使わない) |
| `kGateway` | ゲートウェイ([`BrokerSn`](../../Broker/BrokerSn/README.ja.md) を動かすボード)のアドレス |

## 試す

`BrokerSn` のシリアルにこう出ます。

```
sensors/temperature = 21.5
up = 15
```

## コードの要点

- 番号 1 が `sensors/temperature` になるのは、`BrokerSn` が `addPredefinedTopic(1, "sensors/temperature")` と決めているからです
- 受信も keepalive もないので、`update()` は要りません。値を送ったら、すぐに眠れます
- ビルドのときに `-DTINYMQ_SN_CLIENT_LEVEL=0` を付けると、バッファも減ります([設定の渡し方](../../../docs/guide-advanced.ja.md#2-メモリと設定))

## 次に

確認付きで送ったり、受け取ったりするには [`SnSubscribe`](../SnSubscribe/README.ja.md)。
