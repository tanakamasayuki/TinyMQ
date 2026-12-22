# BrokerPersist

[English](README.md) | [サンプル一覧](../../README.ja.md) | [初心者ガイド](../../../docs/guide-beginner.ja.md)

retain の値と永続セッションを Flash に保存し、ボードを再起動しても引き継ぎます。

## 仕組み

ブローカーが覚えていることは RAM にあるので、電源を切ると消えます。`saveState()` で書き出し、起動したときに `loadState()` で読み戻します。保存先はスケッチが選び、ここでは Flash の中のファイル(LittleFS)を使います。

## 用意するもの

対応するボード: ESP32 / ESP32-S3 / Pico W / Pico 2 W(Wi-Fi)、ESP32-P4(Ethernet)。

ボードのほかに、試すためのクライアントが要ります。下の例は PC の `mosquitto_pub` / `mosquitto_sub` を使います。`192.168.1.20` は、シリアルに出たボードのアドレスに読み替えてください。 LittleFS の場所がないボードでは、Arduino IDE の「ツール」で、ファイルシステムのあるパーティションや Flash の割り当てを選びます(Pico W は「Flash Size」)。

## 設定

スケッチの先頭にあります。

| 名前 | 内容 |
|---|---|
| `kWifiSsid` / `kWifiPass` | 自分の Wi-Fi(Ethernet のボードでは使わない) |

## 試す

```sh
mosquitto_pub -h 192.168.1.20 -t room/setting -r -m 25
```

`state saved` と出たら、ボードをリセットして、値が残っているか見ます。

```sh
mosquitto_sub -h 192.168.1.20 -t room/setting -v
```

```
no saved state        ← 初めて
state saved
state loaded          ← リセットした後
```

## コードの要点

- `loadState()` は、クライアントがつながる前(受け口を開く前)に呼びます
- Flash は書くたびに少しずつ傷むので、変化を 2 秒ためてから書きます
- このサンプルは、retain が変わったときだけ保存します。セッションの変化も残したいなら、数分おきにも `save()` を呼びます
- ESP32 では、初回の起動でフォーマットするため、時間がかかることがあります

## 次に

預かってもらう側は [`ClientSession`](../../Client/ClientSession/README.ja.md)。
