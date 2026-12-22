// en: Persistent session: messages sent while the board was away arrive when it comes back.
// ja: 永続セッション。ボードがいない間に送られたメッセージを、戻ったときに受け取る。
#include "BoardNetwork.h"
#include <TinyMQ.h>

// en: Your Wi-Fi (not used on Ethernet boards).
// ja: 自分の Wi-Fi(Ethernet のボードでは使わない)。
static const char *kWifiSsid = "your-ssid";
static const char *kWifiPass = "your-passphrase";

// en: The broker's name or address: a PC running mosquitto, or a board running BrokerBasic.
// ja: ブローカーの名前かアドレス。mosquitto を動かす PC や、BrokerBasic を動かすボード。
static const char *kBroker = "192.168.1.10";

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
