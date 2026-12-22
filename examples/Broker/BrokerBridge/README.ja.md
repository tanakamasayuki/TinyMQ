# BrokerBridge

[English](README.md) | [サンプル一覧](../../README.ja.md) | [初心者ガイド](../../../docs/guide-beginner.ja.md)

このボードのブローカーと、上流の別のブローカーをつなぎます。`sensors/` の下は上へ、`cmd/` の下は上から届きます。

## 仕組み

**ブリッジ**は、2 つのブローカーの間で、決めたトピックだけを行き来させます。現場の機器はこのボードにつなぐだけでよく、上流との回線が切れても、現場の中のやり取りは止まりません。

## 用意するもの

対応するボード: ESP32 / ESP32-S3 / Pico W / Pico 2 W(Wi-Fi)、ESP32-P4 / CH32V307(Ethernet)。

ボードのほかに、上流になる MQTT ブローカー(PC の mosquitto など)と、試すためのクライアントが要ります。`192.168.1.20` は、シリアルに出たボードのアドレスに読み替えてください。

## 設定

スケッチの先頭にあります。

| 名前 | 内容 |
|---|---|
| `kWifiSsid` / `kWifiPass` | 自分の Wi-Fi(Ethernet のボードでは使わない) |
| `kUpstream` | 上流のブローカーの名前かアドレス |

## 試す

`upstream up` と出たら試します。

```sh
mosquitto_sub -h <上流> -t 'site1/#' -v                     # 上流を見ておく
mosquitto_pub -h 192.168.1.20 -t sensors/t -m 21           # 上流に site1/sensors/t 21

mosquitto_sub -h 192.168.1.20 -t 'cmd/#' -v                # ボードの側を見ておく
mosquitto_pub -h <上流> -t site1/cmd/led -m on             # ボードの側に cmd/led on
```

## コードの要点

- `addTopic()` の引数は、トピック、向き(`kOut` / `kIn` / `kBoth`)、QoS、こちら側に付ける名前、上流側に付ける名前です。`site1/` を付けておくと、現場が増えても上流で区別できます
- 上流が落ちている間の QoS 1 / 2 は、2 KB まで預かり、戻ったら送ります
- TLS や認証が要る上流なら、`NetworkClient` を `WiFiClientSecure` に替え、`bridge.client().setCredentials()` を呼びます

## 次に

両方向(`kBoth`)のときの注意は[上級者ガイド](../../../docs/guide-advanced.ja.md#8-ブリッジ)にあります。
