# ClientMqtt5

[English](README.md) | [サンプル一覧](../../README.ja.md) | [初心者ガイド](../../../docs/guide-beginner.ja.md)

MQTT 5.0 でつなぎ、メッセージに「単位は C」という情報と、60 秒の期限を付けて送ります。自分でも受け取って表示します。

## 仕組み

MQTT 5.0 では、メッセージに**プロパティ**を付けられます。中身の形を変えずに情報を足したり、古くなった値を届けないようにしたりできます。TinyMQ の既定は、どのブローカーでも通じる 3.1.1 です。

## 用意するもの

対応するボード: ESP32 / ESP32-S3 / Pico W / Pico 2 W(Wi-Fi)、ESP32-P4 / CH32V307 / CH32V203RB(Ethernet)。

ボードのほかに、MQTT 5.0 のブローカーが要ります。mosquitto 1.6 以降か、[`BrokerBasic`](../../Broker/BrokerBasic/README.ja.md) を書き込んだ別のボードを使います。

## 設定

スケッチの先頭にあります。

| 名前 | 内容 |
|---|---|
| `kWifiSsid` / `kWifiPass` | 自分の Wi-Fi(Ethernet のボードでは使わない) |
| `kBroker` | ブローカーの名前かアドレス |

## 試す

```
21.5  unit: C
```

PC では `mosquitto_sub -h <ブローカー> -V 5 -t tinymq/v5 -F '%p %P'` で見られます。

## コードの要点

- `setProtocolVersion(tinymq::kMqtt5)` を `connect()` の前に呼びます
- 送るプロパティは `PropWriter` で組み立て、受け取ったものは `PropReader` で読みます
- 5.0 の処理は、`setProtocolVersion()` を呼んだスケッチにだけ入ります

## 次に

5.0 のほかの機能は[上級者ガイド](../../../docs/guide-advanced.ja.md#6-mqtt-50)にあります。
