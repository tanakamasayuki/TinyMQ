# ClientRetain

[English](README.md) | [サンプル一覧](../../README.ja.md) | [初心者ガイド](../../../docs/guide-beginner.ja.md)

10 秒ごとに `tinymq/setting` へ **retain** 付きで送り、自分でも購読して、覚えてあった値か、いま届いた値かを表示します。

## 仕組み

ふつうのメッセージは、その時につながっていた相手にしか届きません。retain を付けると、ブローカーがトピックごとに**最後の 1 つ**を覚えておき、後から購読した相手にすぐ渡します。「いまの設定」「いまの状態」のような値に向いています。

## 用意するもの

対応するボード: ESP32 / ESP32-S3 / Pico W / Pico 2 W(Wi-Fi)、ESP32-P4 / CH32V307 / CH32V203RB(Ethernet)。

ボードのほかに、MQTT ブローカーが要ります。PC の mosquitto([用意のしかた](../../../docs/guide-beginner.ja.md#4-pc-にブローカーを用意する))か、[`BrokerBasic`](../../Broker/BrokerBasic/README.ja.md) を書き込んだ別のボードを使います。

## 設定

スケッチの先頭にあります。

| 名前 | 内容 |
|---|---|
| `kWifiSsid` / `kWifiPass` | 自分の Wi-Fi(Ethernet のボードでは使わない) |
| `kBroker` | ブローカーの名前かアドレス |

## 試す

しばらく動かしてから、ボードをリセットします。起動してすぐ、前に送った値が `stored:` で届きます。

```
stored: saved at 40 s
new:    saved at 10 s
```

覚えている値を消すには、空のメッセージを retain で送ります。

```sh
mosquitto_pub -h <ブローカー> -t tinymq/setting -n -r
```

## コードの要点

- `publish()` の最後の引数 `true` が retain です
- 覚えるのは最後の 1 つだけで、履歴は残りません
- 受け取ったときの `m.retain` が真なら、覚えてあった値です

## 次に

いなくなったことを retain で知らせる [`ClientWill`](../ClientWill/README.ja.md)。
