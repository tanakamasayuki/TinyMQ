# 初心者ガイド

[English](guide-beginner.md) | [README](../README.ja.md) | [サンプル一覧](../examples/README.ja.md) | [上級者ガイド](guide-advanced.ja.md)

メッセージキューや MQTT を使ったことがない人のためのガイドです。「そもそも何のためのものか」から始めて、PC だけで試し、ボードから送り、ボードで受け取り、最後はボードを中心役(ブローカー)にします。

1. [メッセージを「預けて配る」という考え方](#1-メッセージを預けて配るという考え方)
2. [どんなことができるか](#2-どんなことができるか)
3. [MQTT の言葉](#3-mqtt-の言葉)
4. [PC にブローカーを用意する](#4-pc-にブローカーを用意する)
5. [ボードから送る](#5-ボードから送る)
6. [ボードで受け取る](#6-ボードで受け取る)
7. [困りごとから選ぶ機能](#7-困りごとから選ぶ機能)
8. [ボードをブローカーにする](#8-ボードをブローカーにする)
9. [小さな機器を参加させる(MQTT-SN)](#9-小さな機器を参加させるmqtt-sn)
10. [安全のために](#10-安全のために)
11. [うまくいかないとき](#11-うまくいかないとき)

## 1. メッセージを「預けて配る」という考え方

部屋の温度計の値を、画面に出したいとします。いちばん素直なのは、温度計が画面の機器に直接送ることです。

```
温度計 ──→ 画面
```

ところが、使ううちに困ってきます。

- スマホでも見たくなると、温度計のプログラムを書き換えて、送り先を増やすことになる
- 画面の機器のアドレスが変わると、届かなくなる
- 画面の電源が切れていると、温度計が待たされたり、エラーになったりする

そこで、間に**仲介役**を置きます。温度計は「温度は 21.5 度」と仲介役に預けるだけ。知りたい機器は、仲介役に「温度が来たら教えて」と頼んでおきます。

```
温度計 ──預ける──→ 仲介役 ──配る──→ 画面
                          └─配る──→ スマホ
```

こうすると、温度計は、誰がいくつ受け取っているかを知らなくて済みます。スマホを足しても、画面を外しても、温度計のプログラムは変わりません。

このように、メッセージを仲介役に預けて受け渡す仕組みを、広く**メッセージング**や**メッセージキュー**と呼びます。

### 「キュー」と「publish / subscribe」

厳密には、よく似た 2 つの形があります。

| 形 | 1 つのメッセージを受け取るのは | たとえると |
|---|---|---|
| キュー(待ち行列) | 並んで待つ誰か **1 人**。処理されるまで列に残る | 窓口の順番待ち |
| publish / subscribe | 頼んでおいた **全員**。いない人の分は、ふつう残らない | 館内放送、新聞の購読 |

この後に使う **MQTT** は、後の publish / subscribe です。ただし、必要なら「いない間の分を預かる」「何人かで手分けする」というキューのような使い方もできます([7 章](#7-困りごとから選ぶ機能))。

### ふだんの Web(HTTP)との違い

| | HTTP | MQTT |
|---|---|---|
| 動き方 | 聞きに行くと、答えが返る | 起きたときに、向こうから届く |
| 新しい値を知るには | 何度も聞きに行く | 待っていればよい |
| 接続 | 用があるたびにつなぐことが多い | つないだままにする |
| 向いているもの | ページやファイルを取ってくる | 小さな値を、すぐに、何度も、何台にも |

大きなファイルや、過去のデータの検索には向きません。MQTT のブローカーは、メッセージを配る役で、データベースではありません。

## 2. どんなことができるか

| やりたいこと | 流れ |
|---|---|
| 温度や電力を集めて、画面やグラフに出す | センサー → ブローカー → 画面、記録するプログラム |
| スマホや PC から、照明やモーターを動かす | スマホ → ブローカー → ボード |
| 人が来たら、いくつもの機器に一度に知らせる | 人感センサー → ブローカー → 照明、チャイム、スマホ |
| 機器が動いているか見張る | 機器が消えると、ブローカーが知らせる |
| 電池で動くセンサーを使う | 起きて、送って、すぐ眠る |
| いくつもの現場をまとめる | 現場のブローカー → 本部のブローカー |

Home Assistant や Node-RED をはじめ、MQTT を話せるソフトやサービスはたくさんあります。同じブローカーにつなげば、自作のボードと組み合わせられます。

## 3. MQTT の言葉

| 言葉 | 意味 |
|---|---|
| **ブローカー** | 仲介役。すべてのメッセージがここを通る |
| **クライアント** | ブローカーにつなぐもの。ボードも、PC のプログラムも、スマホも |
| **publish** | メッセージを送ること |
| **subscribe**(購読) | 「このトピックが来たら教えて」と頼んでおくこと |
| **トピック** | メッセージの宛名。`home/living/temp` のように `/` で区切る |
| **ペイロード** | メッセージの中身。文字でも数でもバイト列でもよい |

1 つのクライアントが、送る側と受け取る側の両方になれます。

### トピックの付け方

トピックは、前もって登録しておく必要はありません。使いたい名前で送れば、それがトピックになります。大きな分類から小さな分類へ並べると、まとめて購読しやすくなります。

```
home/living/temp
home/living/humidity
home/kitchen/temp
```

購読するときは、まとめて指定する記号(ワイルドカード)が使えます。

| 購読 | 当てはまるもの |
|---|---|
| `home/living/temp` | それだけ |
| `home/+/temp` | `home/living/temp` と `home/kitchen/temp`(`+` は 1 階層ぶん何でも) |
| `home/#` | `home` の下すべて(`#` は最後にだけ書ける) |

大文字と小文字は区別されます。先頭に `/` は付けません。

## 4. PC にブローカーを用意する

まず、ボードを使わずに PC だけで試します。ブローカーには、よく使われている **mosquitto** を使います。

```sh
sudo apt install mosquitto mosquitto-clients   # Debian / Ubuntu
brew install mosquitto                          # macOS
```

Windows では、[mosquitto のサイト](https://mosquitto.org/download/)のインストーラーを使います。

後でボードからもつなげるように、`tinymq.conf` という設定ファイルを作ります(何も指定しないと、この PC の中からしかつなげません)。

```
listener 1883
allow_anonymous true
```

> `allow_anonymous true` は、誰でもつなげる設定です。自宅などの閉じたネットワークで、試す間だけ使ってください。

起動します。このウィンドウは開いたままにします。

```sh
mosquitto -c tinymq.conf -v
```

「アドレスは使用中」という意味のエラーが出たら、インストールしたときに mosquitto がもう動き始めています。Linux なら `sudo systemctl stop mosquitto` で止めてから、もう一度起動します。

### PC の中で、送って、受け取る

別のウィンドウで、受け取る側を動かします。`home/` の下を全部購読します。

```sh
mosquitto_sub -h localhost -t 'home/#' -v
```

さらに別のウィンドウから送ります。

```sh
mosquitto_pub -h localhost -t home/living/temp -m 21.5
```

受け取る側に `home/living/temp 21.5` と出れば成功です。受け取る側をもう 1 つ開いて、両方に届くことも見てください。送る側のコマンドは変わりません。これが publish / subscribe です。

ボードを使うときも、この 2 つのコマンドが確認の道具になります。

## 5. ボードから送る

### 用意するもの

- 次のどれかのボード
  - Wi-Fi: ESP32、ESP32-S3 など(arduino-esp32 3.x)、Raspberry Pi Pico W / Pico 2 W(arduino-pico)
  - Ethernet: ESP32-P4、CH32V307
- Arduino IDE か Arduino CLI
- 4 章の PC。ボードと同じネットワークにつなぎます

### TinyMQ を入れる

Arduino のライブラリのフォルダに置いて、Arduino IDE を起動し直します。

```sh
cd ~/Arduino/libraries      # Windows なら ドキュメント\Arduino\libraries
git clone https://github.com/tanakamasayuki/TinyMQ
```

「ファイル → スケッチ例 → TinyMQ」に、`Client`、`Broker`、`MqttSn` の 3 つに分かれてサンプルが出ます。どれも、機能を 1 つずつ見せる短いものです。ボードが違っても、同じスケッチを使います。

### 最初のサンプル

「Client → [`ClientPublish`](../examples/Client/ClientPublish/README.ja.md)」を開き、先頭の 3 行を自分のものに替えます。

```cpp
static const char *kWifiSsid = "your-ssid";
static const char *kWifiPass = "your-passphrase";
static const char *kBroker = "192.168.1.10";   // mosquitto を動かしている PC のアドレス
```

PC のアドレスは、Linux なら `ip addr`、macOS なら `ifconfig`、Windows なら `ipconfig` で調べます。`localhost` と書くとボード自身のことになるので、使えません。

書き込む前に、PC で待ち受けておきます。

```sh
mosquitto_sub -h localhost -t 'tinymq/#' -v
```

ボードに書き込むと、5 秒ごとに届きます。

```
tinymq/count 0
tinymq/count 1
```

### 中身を読む

MQTT に関わるのは、これだけです。

```cpp
NetworkClient net;             // ふつうの TCP の通信路
TinyMQClient mqtt(net);        // その上で MQTT を話す

// setup() の中
mqtt.setServer(kBroker, 1883);
mqtt.setClientId("tinymq-publish");   // ブローカーの中での名前。ほかと重ならないように
mqtt.connect();

// loop() の中
mqtt.update();                        // 必ず、何度も呼ぶ
mqtt.publish("tinymq/count", text);
```

`update()` は、届いたものを受け取り、「まだつながっています」とブローカーに知らせる役です。呼ばれないと、しばらくしてブローカーに切られます。`loop()` の中で `delay(10000)` のように長く止めないでください。

一緒に入っている `BoardNetwork.h` は、ネットワークにつなぐだけのファイルです。Wi-Fi と Ethernet の違いをここで吸収しています。

## 6. ボードで受け取る

[`ClientSubscribe`](../examples/Client/ClientSubscribe/README.ja.md) を開き、同じように 3 行を替えて書き込みます。シリアルモニタ(115200 bps)に `subscribed` と出たら、PC から送ります。

```sh
mosquitto_pub -h localhost -t tinymq/hello -m world
mosquitto_pub -h localhost -t tinymq/led -m on
```

```
subscribed
tinymq/hello = world
tinymq/led = on
LED on
```

届いたときに動かしたいことは、`onMessage()` に渡した関数に書きます。

```cpp
static void onMessage(const tinymq::Message &m, void *)
{
    // m.topic がトピック、m.payload が中身、m.payloadLen がその長さ
}
```

中身はバイト列で、文字列の終わりの印(NUL)は付いていません。必ず長さと一緒に使います。

2 台あれば、1 台に `ClientPublish`、もう 1 台に `ClientSubscribe` を書き込んでみてください。`ClientSubscribe` は `tinymq/` の下を全部購読しているので、もう 1 台の数が表示されます。お互いのアドレスは、どちらのスケッチにも書いてありません。

## 7. 困りごとから選ぶ機能

ここまでで基本は終わりです。後は、必要になったものを 1 つずつ足します。

| 困りごと | 使うもの | サンプル |
|---|---|---|
| 切れたら、そのまま止まってしまう | 自動でつなぎ直す | [`ClientReconnect`](../examples/Client/ClientReconnect/README.ja.md) |
| たまに届かないと困る | **QoS** 1 / 2: 確認が来るまで送り直す | [`ClientQos`](../examples/Client/ClientQos/README.ja.md) |
| 後からつないだ画面に、次の値が来るまで何も出ない | **retain**: 最後の値を覚えておく | [`ClientRetain`](../examples/Client/ClientRetain/README.ja.md) |
| 機器が止まっても、誰も気づかない | **will**: 消えたらブローカーが知らせる | [`ClientWill`](../examples/Client/ClientWill/README.ja.md) |
| 切れている間のメッセージも受け取りたい | **永続セッション**: 預かってもらう | [`ClientSession`](../examples/Client/ClientSession/README.ja.md) |
| 知らない人につながれたくない | ユーザ名とパスワード | [`ClientAuth`](../examples/Client/ClientAuth/README.ja.md) |
| 途中で読まれたくない | **TLS**: 暗号化 | [`ClientTls`](../examples/Client/ClientTls/README.ja.md) |
| 単位などの情報や、期限を付けたい | MQTT 5.0 のプロパティ | [`ClientMqtt5`](../examples/Client/ClientMqtt5/README.ja.md) |
| 同じ仕事を、何台かで手分けしたい | 5.0 の**共有購読**: `$share/組の名前/トピック` で購読する | [上級者ガイド](guide-advanced.ja.md#6-mqtt-50) |

使わない機能のコードはスケッチに入らないので、「大きくなるから」と避ける必要はありません。

## 8. ボードをブローカーにする

PC を動かし続けたくないなら、ボードをブローカーにできます。[`BrokerBasic`](../examples/Broker/BrokerBasic/README.ja.md) の Wi-Fi の設定を替えて書き込むと、アドレスが出ます。

```
TinyMQ BrokerBasic
Broker at 192.168.1.20
```

`-h` にこのアドレスを付ければ、4 章と同じコマンドで使えます。

```sh
mosquitto_sub -h 192.168.1.20 -t 'home/#' -v
mosquitto_pub -h 192.168.1.20 -t home/living/temp -m 21.5
```

5 章と 6 章のサンプルの `kBroker` をこのアドレスに替えれば、PC なしで、ボードだけの仕組みになります。

中身は短いものです。

```cpp
TinyMQBroker broker;           // ブローカー本体
TinyMQLwipListener tcp(1883);  // クライアントの受け口

// setup() の中
broker.begin();
tcp.begin();
broker.addListener(tcp);       // 受け口を登録する

// loop() の中
broker.update();
```

既定では、同時に 8 台までつなげます。機能を足すときのサンプルです。

| やりたいこと | サンプル |
|---|---|
| ブローカーのボード自身も、送ったり受け取ったりする | [`BrokerLocal`](../examples/Broker/BrokerLocal/README.ja.md) |
| パスワードを付け、使えるトピックを決める | [`BrokerAuth`](../examples/Broker/BrokerAuth/README.ja.md) |
| 再起動しても、retain などを忘れないようにする | [`BrokerPersist`](../examples/Broker/BrokerPersist/README.ja.md) |
| 接続数やメモリの様子を見る | [`BrokerSys`](../examples/Broker/BrokerSys/README.ja.md) |
| ほかのブローカーと、一部のトピックを共有する | [`BrokerBridge`](../examples/Broker/BrokerBridge/README.ja.md) |

## 9. 小さな機器を参加させる(MQTT-SN)

MQTT は TCP を使い、つないだままにします。メモリの少ないマイコンや、電池で動く機器には、これが重いことがあります。**MQTT-SN** は、そのための軽い仲間です。

| | MQTT | MQTT-SN |
|---|---|---|
| 通信 | TCP。つないだまま | UDP。短いパケット |
| トピック | 毎回、名前を送る | 番号で済む |
| 接続 | 必要 | 送るだけなら、しなくてもよい |
| つなぐ相手 | ブローカー | **ゲートウェイ**(MQTT に読み替える役) |

TinyMQ のブローカーは、ゲートウェイも兼ねられます。

1. 1 台目に [`BrokerSn`](../examples/Broker/BrokerSn/README.ja.md) を書き込み、アドレスを控える
2. 2 台目の [`SnPublish`](../examples/MqttSn/SnPublish/README.ja.md) の `kGateway` を、そのアドレスに替えて書き込む

```cpp
static const IPAddress kGateway(192, 168, 1, 20);
```

1 台目のシリアルに `sensors/temperature = 21.5` と出ます。PC の `mosquitto_sub -h 192.168.1.20 -t '#' -v` にも、ふつうの MQTT のメッセージとして届きます。

接続して受け取るなら [`SnSubscribe`](../examples/MqttSn/SnSubscribe/README.ja.md)、眠りながら使うなら [`SnSleep`](../examples/MqttSn/SnSleep/README.ja.md) を見てください。

## 10. 安全のために

ここまでの例は、試すために、誰でもつなげて、中身も暗号化されない形にしてあります。使い続けるときは、次のことをしてください。

- ブローカーを、インターネットから直接つなげる場所に置かない
- ユーザ名とパスワードを付ける(mosquitto の設定か、[`BrokerAuth`](../examples/Broker/BrokerAuth/README.ja.md))
- パスワードは、そのままの文字で流れます。信用できないネットワークを通るなら、[`ClientTls`](../examples/Client/ClientTls/README.ja.md) で暗号化する
- TinyMQ のブローカーは TLS を受け付けず、MQTT-SN には暗号もパスワードもありません。閉じたネットワークか、[TinyWG](https://github.com/tanakamasayuki/TinyWG) の WireGuard のトンネルの中で使う

## 11. うまくいかないとき

最初に、PC で `mosquitto_sub -h <ブローカー> -t '#' -v` を動かし、実際に何が流れているかを見ます。送る側と受け取る側の、どちらの問題かがわかります。

| 症状 | 見るところ |
|---|---|
| `Address:` の後に何も出ない | Wi-Fi の名前とパスワード。ESP32(無印)、ESP32-S3、Pico W は 2.4 GHz の Wi-Fi だけにつながる。Ethernet ならケーブル |
| `not connected, reason 0x80` | ブローカーのアドレス。PC のファイアウォールが 1883 番を止めていないか。設定ファイルに `listener 1883` があるか |
| `not connected, reason 0x86` / `0x87` | ユーザ名とパスワード |
| `not connected, reason 0x85` | Client ID が空か、受け付けてもらえない |
| つながるが、すぐ切れるのを繰り返す | 同じ Client ID の機器がもう 1 台ないか。`loop()` で `update()` を呼んでいるか |
| 送っているのに届かない | トピックのつづり、大文字と小文字、先頭の `/` |
| つなぎ直した後、届かなくなる | 購読を `setup()` ではなく `onConnect()` の中でしているか |
| 長いメッセージだけ届かない | 受信バッファ(既定 1024 バイト)より大きいものは捨てる。`TINYMQ_MAX_PACKET` を大きくする |
| MQTT-SN が届かない | `kGateway` のアドレス。相手が `BrokerSn` か(`BrokerBasic` は MQTT-SN を受け付けない) |

理由の番号の一覧は [API リファレンス](api.ja.md#理由コード)にあります。

## 次に読むもの

- [サンプル一覧](../examples/README.ja.md): 機能から探す
- [上級者ガイド](guide-advanced.ja.md): メモリの調整、受け口の選び方、MQTT 5.0、ブリッジ
- [API リファレンス](api.ja.md): すべてのクラスとメソッド
