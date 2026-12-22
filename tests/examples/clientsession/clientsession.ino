// Generated from examples/Client/ClientSession/ClientSession.ino by tests/tools/sync_examples.py:
// do not edit. Settings come from tests/.env (build_config.toml).
#ifndef WIFI_SSID
#define WIFI_SSID ""
#define WIFI_PASSWORD ""
#endif
#ifndef HOST_IP
#define HOST_IP ""
#endif
#define PC_IP (sizeof(HOST_IP) > 1 ? HOST_IP : "127.0.0.1")
// en: Persistent session: messages sent while the board was away arrive when it comes back.
// ja: 永続セッション。ボードがいない間に送られたメッセージを、戻ったときに受け取る。
#include "BoardNetwork.h"
#include <TinyMQ.h>

// en: Your Wi-Fi (not used on Ethernet boards).
// ja: 自分の Wi-Fi(Ethernet のボードでは使わない)。
static const char *kWifiSsid = WIFI_SSID;
static const char *kWifiPass = WIFI_PASSWORD;

// en: The broker's name or address: a PC running mosquitto, or a board running BrokerBasic.
// ja: ブローカーの名前かアドレス。mosquitto を動かす PC や、BrokerBasic を動かすボード。
static const char *kBroker = PC_IP;

NetworkClient net;
TinyMQClient mqtt(net);

static void onMessage(const tinymq::Message &m, void *)
{
    Serial.print(m.topic);
    Serial.print(" = ");
    Serial.write(m.payload, m.payloadLen);
    Serial.println();
}

// en: `resumed`: the broker still had our session, with its subscriptions.
// ja: resumed: ブローカーに前のセッションが残っていた。購読もそのまま残っている。
static void onConnect(uint8_t reason, bool resumed, void *)
{
    if (reason != tinymq::kSuccess)
        return;
    Serial.println(resumed ? "session resumed" : "new session");
    if (!resumed)
        mqtt.subscribe("tinymq/inbox", 1);  // en: QoS 0 is not kept / ja: QoS 0 はためてもらえない
}

void setup()
{
    Serial.begin(115200);
    for (uint32_t t = millis(); !Serial.available() && millis() - t < 60000;)
        delay(10);  // until the test sends a byte: its serial monitor may attach late
    while (Serial.available())
        Serial.read();
    delay(500);
    Serial.println("TinyMQ ClientSession");
    Serial.print("Address: ");
    Serial.println(networkBegin(kWifiSsid, kWifiPass));

    mqtt.setServer(kBroker, 1883);
    mqtt.setClientId("tinymq-session");  // en: the session goes by this name / ja: セッションはこの名前で見分けられる
    mqtt.setCleanSession(false);         // en: keep it / ja: セッションを残す
    mqtt.setReconnectInterval(5000);  // en: try again every 5 s / ja: つながらなければ 5 秒ごとにやり直す
    mqtt.onMessage(onMessage);
    mqtt.onConnect(onConnect);
    if (!mqtt.connect()) {
        Serial.print("not connected, reason 0x");
        Serial.println(mqtt.lastReason(), HEX);
    }
}

void loop()
{
    mqtt.update();

    // en: Leave for 10 s, every 30 s.
    // ja: 30 秒ごとに、10 秒間いなくなる。
    static uint32_t since = millis();
    static bool away = false;
    if (!away && millis() - since >= 20000) {
        mqtt.disconnect();
        Serial.println("away");
        away = true;
        since = millis();
    } else if (away && millis() - since >= 10000) {
        mqtt.connect();
        away = false;
        since = millis();
    }
}
