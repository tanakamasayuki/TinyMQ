# SnSleep

[English](README.md) | [サンプル一覧](../../README.ja.md) | [初心者ガイド](../../../docs/guide-beginner.ja.md)

値を 1 つ送って眠り、10 秒後に、眠っている間に届いたメッセージをまとめて受け取ります。

## 仕組み

電池で動く機器は、ずっと待ち受けていられません。MQTT-SN では「30 秒以内に聞きに来る」と伝えて眠ると、ゲートウェイがその間のメッセージを**預かります**。起きて聞くと、まとめて渡してくれます。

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

`asleep` と出ている間に、PC からゲートウェイのボードへ送ります。

```sh
mosquitto_pub -h <ゲートウェイ> -t cmd/x -m hello
```

```
connected
asleep
checking
cmd/x = hello
```

## コードの要点

- `sleep(30)` の時間の中で `checkMessages()` を呼びます。過ぎると、ゲートウェイは機器が消えたとみなします
- `checkMessages()` の後も、眠ったままの扱いです。送りたいときは `connect()` で起きます
- このサンプルは待つだけで、消費電力は下がりません。`delay()` のところで、無線を切ったり、ライトスリープを使ったりします。ディープスリープでは RAM が消えるので、起動からやり直しになります

## 次に

接続せずに送るだけなら [`SnPublish`](../SnPublish/README.ja.md) の方が簡単です。
