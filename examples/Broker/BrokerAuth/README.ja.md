# BrokerAuth

[English](README.md) | [サンプル一覧](../../README.ja.md) | [初心者ガイド](../../../docs/guide-beginner.ja.md)

ユーザ名とパスワードを確かめ、ユーザごとに使えるトピックを決めます。`admin` は何でもでき、`sensor` は `sensors/` の下へ送ることしかできません。

## 仕組み

確かめることは 2 つあります。**認証**は「つないできたのは誰か」、**認可**は「その人が、このトピックに送ってよいか、購読してよいか」です。どちらも、スケッチの関数が答えます。

## 用意するもの

対応するボード: ESP32 / ESP32-S3 / Pico W / Pico 2 W(Wi-Fi)、ESP32-P4 / CH32V307(Ethernet)。

ボードのほかに、試すためのクライアントが要ります。下の例は PC の `mosquitto_pub` / `mosquitto_sub` を使います。`192.168.1.20` は、シリアルに出たボードのアドレスに読み替えてください。

## 設定

スケッチの先頭にあります。

| 名前 | 内容 |
|---|---|
| `kWifiSsid` / `kWifiPass` | 自分の Wi-Fi(Ethernet のボードでは使わない) |
| `onAuthenticate()` の中 | ユーザ名とパスワード。**必ず変える** |

## 試す

```sh
mosquitto_sub -h 192.168.1.20 -u admin -P admin-password -t '#' -v
mosquitto_pub -h 192.168.1.20 -u sensor -P sensor-password -t sensors/t -m 20    # 届く
mosquitto_pub -h 192.168.1.20 -u sensor -P sensor-password -t cmd/led -m on      # 届かない
mosquitto_pub -h 192.168.1.20 -u sensor -P wrong -t sensors/t -m 20              # つながらない
```

最後の行では、シリアルに `refused a login` と出ます。

## コードの要点

- 許されない publish を 3.1.1 のクライアントから送ると、エラーにはならず、ブローカーが捨てます。5.0 では理由が返ります
- 名前とパスワードは `Bytes` という型で渡されます。`equals()` で比べます
- パスワードは暗号化されずに流れます。このブローカーは TLS を受け付けないので、閉じたネットワークか、[TinyWG](https://github.com/tanakamasayuki/TinyWG) のトンネルの中で使ってください

## 次に

つなぐ側は [`ClientAuth`](../../Client/ClientAuth/README.ja.md)。
