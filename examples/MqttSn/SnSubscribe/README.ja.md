# SnSubscribe

[English](README.md) | [サンプル一覧](../../README.ja.md) | [初心者ガイド](../../../docs/guide-beginner.ja.md)

ゲートウェイに接続し、10 秒ごとに `sensors/uptime` を確認付きで送り、`cmd/` の下に届いたものを表示します。

## 仕組み

接続すると、MQTT-SN でも、好きなトピック名、QoS 0〜2、購読が使えます。名前は最初に 1 回だけ送り(**登録**)、後はゲートウェイが割り当てた番号でやり取りするので、パケットは短いままです。登録は自動です。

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

`connected` と出たら、PC からゲートウェイのボードへ送ります。

```sh
mosquitto_pub -h <ゲートウェイ> -t cmd/led -m on
```

```
connected
cmd/led = on
```

## コードの要点

- 接続や確認付きの送信は、返事が来るまで待ちます。`setRetry(2000, 3)` は、2 秒ごとに 3 回まで送り直して諦める設定です。既定は 10 秒なので、相手がいないと長く待ちます
- `onMessage()` の中では、送信や購読をしないでください(待つ処理なので)。覚えておいて、`loop()` でします
- `m.topic` は、名前のわからない番号で届くと空(`nullptr`)です

## 次に

電池で動かすなら [`SnSleep`](../SnSleep/README.ja.md)。
