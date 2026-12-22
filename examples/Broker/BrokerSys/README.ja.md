# BrokerSys

[English](README.md) | [サンプル一覧](../../README.ja.md) | [初心者ガイド](../../../docs/guide-beginner.ja.md)

ブローカーの接続数やメモリの使用量を、10 秒ごとにシリアルに出します。同じ内容を `$SYS/broker/...` のトピックでも知らせるので、離れた PC からも見られます。

## 仕組み

`$SYS` で始まるトピックは、ブローカーが自分の様子を知らせるための場所です。名前は mosquitto に合わせてあるので、同じ監視の道具が使えます。`#` の購読には含まれません。

## 用意するもの

対応するボード: ESP32 / ESP32-S3 / Pico W / Pico 2 W(Wi-Fi)、ESP32-P4 / CH32V307(Ethernet)。

ボードのほかに、試すためのクライアントが要ります。下の例は PC の `mosquitto_pub` / `mosquitto_sub` を使います。`192.168.1.20` は、シリアルに出たボードのアドレスに読み替えてください。

## 設定

スケッチの先頭にあります。

| 名前 | 内容 |
|---|---|
| `kWifiSsid` / `kWifiPass` | 自分の Wi-Fi(Ethernet のボードでは使わない) |

## 試す

```sh
mosquitto_sub -h 192.168.1.20 -t '$SYS/#' -v
```

```
clients 1, subscriptions 1, retained 11, pool 1240/16384, dropped 0
```

## コードの要点

- `dropped` が増えるときは、キューかプールが足りません。`TINYMQ_BROKER_MAX_QUEUED` や `TINYMQ_BROKER_POOL_BYTES` を大きくします([設定](../../../docs/guide-advanced.ja.md#2-メモリと設定))
- `$SYS` は、`setSysInterval()` を呼ばなければ出ず、そのコードも入りません
- `$SYS` は retain の枠を 11 使います

## 次に

[上級者ガイドの診断](../../../docs/guide-advanced.ja.md#11-診断)に、ほかに見られるものがあります。
