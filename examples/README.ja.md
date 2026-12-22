# サンプル一覧

[English](README.md) | [README](../README.ja.md) | [初心者ガイド](../docs/guide-beginner.ja.md)

1 つのサンプルは、1 つの機能だけを見せます。機種別には分かれていません。同じスケッチが、Wi-Fi のボードでも Ethernet のボードでも動きます。それぞれの README に、仕組み、用意するもの、試し方があります。

初めてなら、`ClientPublish` → `ClientSubscribe` → `BrokerBasic` の順がおすすめです。

## Client: ブローカーにつなぐ

| サンプル | 見せること |
|---|---|
| [`ClientPublish`](Client/ClientPublish/README.ja.md) | メッセージを送る |
| [`ClientSubscribe`](Client/ClientSubscribe/README.ja.md) | メッセージを受け取り、LED を動かす |
| [`ClientReconnect`](Client/ClientReconnect/README.ja.md) | 切れたら、自動でつなぎ直す |
| [`ClientQos`](Client/ClientQos/README.ja.md) | 確認が来るまで送り直す(QoS 0 / 1 / 2) |
| [`ClientRetain`](Client/ClientRetain/README.ja.md) | 最後の値を、後から来た相手にも渡す |
| [`ClientWill`](Client/ClientWill/README.ja.md) | 消えたことを、ブローカーに知らせてもらう |
| [`ClientSession`](Client/ClientSession/README.ja.md) | いない間のメッセージを預かってもらう |
| [`ClientAuth`](Client/ClientAuth/README.ja.md) | ユーザ名とパスワードでつなぐ |
| [`ClientTls`](Client/ClientTls/README.ja.md) | TLS で暗号化する |
| [`ClientMqtt5`](Client/ClientMqtt5/README.ja.md) | MQTT 5.0 で、情報や期限を付けて送る |

## Broker: ボードをブローカーにする

| サンプル | 見せること |
|---|---|
| [`BrokerBasic`](Broker/BrokerBasic/README.ja.md) | クライアントどうしを仲立ちする |
| [`BrokerLocal`](Broker/BrokerLocal/README.ja.md) | スケッチ自身も、送ったり受け取ったりする |
| [`BrokerAuth`](Broker/BrokerAuth/README.ja.md) | ユーザと、使えるトピックを決める |
| [`BrokerSys`](Broker/BrokerSys/README.ja.md) | 接続数やメモリの様子を見る(`$SYS`) |
| [`BrokerPersist`](Broker/BrokerPersist/README.ja.md) | 再起動しても忘れない |
| [`BrokerBridge`](Broker/BrokerBridge/README.ja.md) | 上流のブローカーとつなぐ |
| [`BrokerSn`](Broker/BrokerSn/README.ja.md) | MQTT-SN の小さな機器も受け入れる |
| [`BrokerTcpServer`](Broker/BrokerTcpServer/README.ja.md) | lwIP のないネットワークで受け付ける |

## MqttSn: 小さな機器から送る

相手には `BrokerSn` を使います。

| サンプル | 見せること |
|---|---|
| [`SnPublish`](MqttSn/SnPublish/README.ja.md) | 接続せずに送る(QoS −1) |
| [`SnSubscribe`](MqttSn/SnSubscribe/README.ja.md) | 接続して、送り、受け取る |
| [`SnSleep`](MqttSn/SnSleep/README.ja.md) | 眠っている間のメッセージを預かってもらう |

## 共通のこと

- 設定は、スケッチの先頭にまとめてあります
- `BoardNetwork.h` は、ネットワークにつなぐだけのファイルです。中身はどのサンプルでも同じです。自分のスケッチに、つなぐ処理がもうあるなら要りません
- Arduino CLI では、`sketch.yaml` のプロファイルでボードを選べます。例: `arduino-cli compile --profile picow examples/Client/ClientPublish`
- CH32V307 では、ボードのメニューで RAM を 128 KB にします(Flash / RAM の割り当て 192K / 128K)。プロファイルではそうなっています。CH32V では、ブローカーの表の既定値が小さくなります([上級者ガイド](../docs/guide-advanced.ja.md#2-メモリと設定))。CH32V203RB は RAM が少なくブローカーは入らないので、Client と MqttSn のサンプルにだけプロファイルがあります
