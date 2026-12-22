# ClientAuth

[English](README.md) | [サンプル一覧](../../README.ja.md) | [初心者ガイド](../../../docs/guide-beginner.ja.md)

ユーザ名とパスワードを求めるブローカーにつなぎ、断られたら理由を表示します。

## 仕組み

ブローカーは、つないできた相手をユーザ名とパスワードで確かめられます。実際に使うブローカーでは、必ず付けてください。

## 用意するもの

対応するボード: ESP32 / ESP32-S3 / Pico W / Pico 2 W(Wi-Fi)、ESP32-P4 / CH32V307 / CH32V203RB(Ethernet)。

ボードのほかに、認証を付けた MQTT ブローカーが要ります。[`BrokerAuth`](../../Broker/BrokerAuth/README.ja.md) を書き込んだ別のボードか、PC の mosquitto を使います。mosquitto なら、パスワードのファイルを作って、設定に書きます。

```sh
mosquitto_passwd -c -b users.txt user password
```

```
listener 1883
allow_anonymous false
password_file users.txt
```

## 設定

スケッチの先頭にあります。

| 名前 | 内容 |
|---|---|
| `kWifiSsid` / `kWifiPass` | 自分の Wi-Fi(Ethernet のボードでは使わない) |
| `kBroker` | ブローカーの名前かアドレス |
| `kUser` / `kPassword` | ユーザ名とパスワード |

## 試す

合っていれば `logged in`、間違っていれば次のように出ます。

```
refused: check the user name and password
```

## コードの要点

- `setCredentials()` は `connect()` の前に呼びます
- 断られた理由は `lastReason()` でわかります
- **パスワードはそのままの文字で流れます。** 信用できないネットワークでは、[`ClientTls`](../ClientTls/README.ja.md) で暗号化してください

## 次に

ブローカーの側は [`BrokerAuth`](../../Broker/BrokerAuth/README.ja.md)。
