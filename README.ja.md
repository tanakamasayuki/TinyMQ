# TinyMQ

[English](README.md)

Arduino のボードで **MQTT** を使うためのライブラリです。MQTT は、機器どうしが短いメッセージをやり取りするための、軽い約束ごと(プロトコル)です。

送る側は「居間の温度」のような**トピック**(宛名)を付けて送るだけ、受け取る側は、ほしいトピックを登録しておくだけです。間に立つ**ブローカー**が、登録した相手みんなに配ります。相手の住所も、相手が何台いるかも、知らなくて済みます。

```
温度計のボード ──「home/living/temp」21.5 ──▶ ブローカー ──▶ スマホ
                                                    ├──▶ 記録用の PC
                                                    └──▶ エアコンのボード
```

TinyMQ には、送る・受け取る側(**クライアント**)と、配る側(**ブローカー**)の両方が入っています。PC やクラウドのブローカーにつなぐことも、ボード自身をブローカーにして、LAN の中だけで完結させることもできます。

**初めての方は [初心者ガイド](docs/guide-beginner.ja.md) からどうぞ。** 「メッセージキューとは何か」「何ができるのか」から順に説明し、ボードがなくても PC だけで試せます。

## どれを使うか

| やりたいこと | 使うもの | 最初のサンプル |
|---|---|---|
| ブローカーに値を送る、指示を受け取る | `TinyMQClient` | [`ClientPublish`](examples/Client/ClientPublish/README.ja.md)、[`ClientSubscribe`](examples/Client/ClientSubscribe/README.ja.md) |
| ボードをブローカーにする | `TinyMQBroker` | [`BrokerBasic`](examples/Broker/BrokerBasic/README.ja.md) |
| ボードのブローカーを、上流のブローカーにつなぐ | `TinyMQBridge` | [`BrokerBridge`](examples/Broker/BrokerBridge/README.ja.md) |
| TCP が重い小さな機器から、UDP で送る(MQTT-SN) | `TinyMQClientSn` | [`SnPublish`](examples/MqttSn/SnPublish/README.ja.md) |
| その MQTT-SN の機器を、ボードのブローカーで受け入れる | `TinyMQSnListener` | [`BrokerSn`](examples/Broker/BrokerSn/README.ja.md) |

## 特徴

- **クライアント**: MQTT 3.1.1 / 5.0。Arduino の `Client` の上で動くので、Wi-Fi でも Ethernet でも使えます。TLS 対応の `Client` を渡せば暗号化もできます
- **ブローカー**: MQTT 3.1 / 3.1.1 / 5.0。QoS 0 / 1 / 2、retain、will、永続セッション、共有購読、認証と認可、`$SYS`、保存と復元。スケッチ自身も publish / subscribe できます
- **MQTT-SN 1.2**: ゲートウェイはブローカーに組み込みで、TCP のクライアントと同じトピックでやり取りします
- **使う機能の分だけ**: `#include` は 1 つですが、使わないクラスや機能のコードはリンクされません([フットプリント](#フットプリント同じ機能のスケッチに-tinymq-を足した分))
- **持ち運べる**: プロトコルの処理(`tinymq::` の名前空間)は、lwIP にも Arduino API にも依存しません。mosquitto と paho-mqtt を相手に自動テストしています

MQTT-SN には暗号も認証もありません。離れた場所をつなぐときは、[TinyWG](https://github.com/tanakamasayuki/TinyWG) のようなトンネルの中で使います。

## ドキュメント

- [初心者ガイド](docs/guide-beginner.ja.md): メッセージキューとは何か、何ができるのかから、PC だけでの体験、ボードでの送受信、ボードをブローカーにするところまで
- [サンプル一覧](examples/README.ja.md): 機能ごとの短いスケッチと、それぞれの説明
- [上級者ガイド](docs/guide-advanced.ja.md): 構成、メモリと設定、受け口の選び方、QoS とセッション、MQTT 5.0、MQTT-SN、ブリッジ、永続化、認証と認可、実行モデル
- [API リファレンス](docs/api.ja.md): すべての公開クラスとメソッド
- [仕様書](SPEC.ja.md): 設計と計測値
- [テスト](tests/README.ja.md): テストの一覧と動かし方

## サンプル

1 つの機能につき 1 つのサンプルがあり、機種別には分かれていません。どれにも、仕組みと試し方を書いた README が付いています。

- **Client**: 送る、受け取る、つなぎ直す、QoS、retain、will、セッション、認証、TLS、MQTT 5.0
- **Broker**: 基本、スケッチ自身の送受信、認証と認可、`$SYS`、保存、ブリッジ、MQTT-SN、lwIP のないネットワーク
- **MqttSn**: 接続せずに送る、送受信、スリープ

[サンプル一覧](examples/README.ja.md)から選んでください。

## 対応状況

| コア | クライアント | ブローカー | MQTT-SN | 確認状況 |
|---|---|---|---|---|
| ESP32 / ESP32-S3 (arduino-esp32 3.3) | ○ | ○(`TinyMQLwipListener` / `TinyMQTcpListener`) | ゲートウェイ / クライアント | 実機で確認(Wi-Fi 越しの相互接続試験すべて) |
| RP2040 / RP2350 (arduino-pico 6.3、Pico W / Pico 2 W) | ○ | ○(FreeRTOS モードは `TinyMQLwipListener` 未対応) | ゲートウェイ / クライアント | ビルドのみ |
| CH32V307 (ArduinoCore-CH32RV 0.36、Ethernet、RAM 128 KB の割り当て) | ○ | ○(`TinyMQLwipListener`、小さめの既定値) | ゲートウェイ / クライアント | 実機で確認(Ethernet 越しの相互接続試験とサンプル) |
| lang-ship:host(PC 上のテスト用) | ○ | ○(`TinyMQTcpListener`) | ゲートウェイ / クライアント | mosquitto / paho-mqtt と相互接続テスト済み |

`Client` / `UDP` を持つコアなら、クライアントは原則どこでも動きます(W5500 などの Ethernet ライブラリを含む)。

### フットプリント(同じ機能のスケッチに TinyMQ を足した分)

| | ESP32 Flash | ESP32 RAM | CH32V307 Flash | CH32V307 RAM |
|---|---|---|---|---|
| `TinyMQClient` | +8.6 | +4.6 | +8.4 | +4.6 |
| `TinyMQClient`、MQTT 5.0 を使う | +10.3 | +4.6 | +9.8 | +4.6 |
| `TinyMQBroker`(TCP のみ) | +22.0 | +37.3 | +17.5 | +21.7 |
| `TinyMQBroker` + `TinyMQSnListener` | +36.5 | +47.4 | +27.9 | +28.9 |
| `TinyMQBroker` + `TinyMQBridge` | +31.1 | +44.4 | +26.2 | +28.8 |
| `TinyMQClientSn`(接続して送受信) | +7.8 | +1.2 | +4.5 | +1.2 |
| `TinyMQClientSn`(QoS −1 の送信のみ) | +4.6 | +1.2 | +1.0 | +1.2 |

既定の設定、KB 単位、RAM は静的な分です(ESP32 はコア 3.3.13、CH32V307 はコア 0.36.0。CH32V の既定値は小さめ)。`python3 tests/tools/size_report.py` で測り直せます。

ブローカーの RAM は、ほぼ接続ごとの受信バッファ(既定 8 × 1 KB)、セッションごとの送信キュー、メッセージプール(既定 16 KB)です。動的確保はしません(プールを `begin()` で 1 回だけ確保する設定もあります)。

## 使い方(クライアント)

```cpp
#include <WiFi.h>
#include <TinyMQ.h>

WiFiClient net;
TinyMQClient mqtt(net);

void onMessage(const tinymq::Message &m, void *)
{
    Serial.printf("%s: %.*s\n", m.topic, (int)m.payloadLen, (const char *)m.payload);
}

void setup()
{
    // ... Wi-Fi に接続する
    mqtt.setServer(IPAddress(192, 168, 1, 10), 1883);
    mqtt.setClientId("esp32-1");
    mqtt.onMessage(onMessage);
    mqtt.connect();
    mqtt.subscribe("cmd/#", 1);
}

void loop()
{
    mqtt.update();
    // mqtt.publish("sensors/t", "21.5", 1);
}
```

## 使い方(ブローカー)

```cpp
#include <WiFi.h>
#include <WiFiUdp.h>
#include <TinyMQ.h>

TinyMQBroker broker;
TinyMQLwipListener tcp(1883);   // MQTT 3.1.1 / 5.0
WiFiUDP udp;
TinyMQSnListener sn(udp);       // MQTT-SN 1.2

void setup()
{
    // ... Wi-Fi に接続する
    broker.begin();
    tcp.begin();
    udp.begin(1884);
    broker.addListener(tcp);
    broker.addListener(sn);
}

void loop()
{
    broker.update();
}
```

`broker.subscribe()` / `broker.publish()` で、スケッチ自身もブローカーの中で購読・送信できます。

## 使い方(MQTT-SN クライアント)

```cpp
NetworkUDP udp;                 // ESP32 なら WiFiUDP
TinyMQClientSn sn(udp);

void setup()
{
    // ... ネットワークに接続する
    udp.begin(0);
    sn.setGateway(IPAddress(192, 168, 1, 20), 1884);
    sn.publishPredefined(1, "21.5");      // QoS -1: 接続なしで送れる
    sn.connect("ch32-1");                 // 接続すると購読や QoS 1 / 2 も使える
    sn.subscribe("cmd/#", 1);
}

void loop()
{
    sn.update();
}
```

## 設定(ビルド時)

`-D` で上書きできます(`src/tinymq/mq_config.h`)。主なもの:

| マクロ | 既定値 | |
|---|---|---|
| `TINYMQ_MAX_PACKET` | 1024 | 受け付けるパケットの最大長(クライアントのバッファ) |
| `TINYMQ_BROKER_MAX_CLIENTS` | 8 | ブローカーの同時接続数(TCP と MQTT-SN の合計) |
| `TINYMQ_BROKER_MAX_SESSIONS` | 16 | 保持するセッション数(切断中の永続セッションを含む) |
| `TINYMQ_BROKER_POOL_BYTES` | 16384 | メッセージプール。0 なら `begin()` で確保 |
| `TINYMQ_ENABLE_MQTT5` | 1 | ブローカーで 5.0 を受け付ける |
| `TINYMQ_ENABLE_QOS2_DELIVERY` | 1 | ブローカーから購読者への QoS 2 の配送 |
| `TINYMQ_SN_CLIENT_LEVEL` | 2 | MQTT-SN クライアントの機能の段階(0 / 1 / 2) |

すべての設定は[上級者ガイド](docs/guide-advanced.ja.md)にあります。

## 制限

- IPv4 のみ(MQTT-SN のゲートウェイ / クライアント)
- ブローカー側の TLS、MQTT over WebSocket、MQTT-SN 2.0 は対象外
- ブリッジが上流が落ちている間に預かるのは、QoS 1 / 2 を `TINYMQ_BRIDGE_QUEUE_BYTES`(既定 2 KB)まで。再起動では消えます
- arduino-pico の FreeRTOS モードでは `TinyMQLwipListener` を使えません(`TinyMQTcpListener` を使います)

## ライセンス

MIT。第三者のコードは含みません。プロトコルは OASIS の公開仕様(MQTT 3.1.1、MQTT 5.0、MQTT-SN 1.2)から実装しています。
