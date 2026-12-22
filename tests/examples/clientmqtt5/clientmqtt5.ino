// Generated from examples/Client/ClientMqtt5/ClientMqtt5.ino by tests/tools/sync_examples.py:
// do not edit. Settings come from tests/.env (build_config.toml).
#ifndef WIFI_SSID
#define WIFI_SSID ""
#define WIFI_PASSWORD ""
#endif
#ifndef HOST_IP
#define HOST_IP ""
#endif
#define PC_IP (sizeof(HOST_IP) > 1 ? HOST_IP : "127.0.0.1")
// en: MQTT 5.0: attach properties to a message - a name and value, and how long it is worth delivering.
// ja: MQTT 5.0。メッセージに、名前と値の組や、いつまで届ける価値があるかを付ける。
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
    Serial.write(m.payload, m.payloadLen);
    tinymq::PropReader reader(m.props);
    tinymq::Property p;
    while (reader.next(p)) {
        if (p.id == tinymq::kUserProperty) {
            Serial.print("  ");
            Serial.write(p.data.data, p.data.len);
            Serial.print(": ");
            Serial.write(p.data2.data, p.data2.len);
        }
    }
    Serial.println();
}

static void onConnect(uint8_t reason, bool, void *)
{
    if (reason == tinymq::kSuccess)
        mqtt.subscribe("tinymq/v5");  // en: our own messages, to see them come back / ja: 自分で送ったものを受け取ってみる
}

void setup()
{
    Serial.begin(115200);
    for (uint32_t t = millis(); !Serial.available() && millis() - t < 60000;)
        delay(10);  // until the test sends a byte: its serial monitor may attach late
    while (Serial.available())
        Serial.read();
    delay(500);
    Serial.println("TinyMQ ClientMqtt5");
    Serial.print("Address: ");
    Serial.println(networkBegin(kWifiSsid, kWifiPass));

    mqtt.setServer(kBroker, 1883);
    mqtt.setClientId("tinymq-v5");
    mqtt.setProtocolVersion(tinymq::kMqtt5);  // en: the default is 3.1.1 / ja: 既定は 3.1.1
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

    static uint32_t last = 0;
    if (mqtt.connected() && millis() - last >= 5000) {
        last = millis();
        uint8_t buf[48];
        tinymq::PropWriter props(buf, sizeof(buf));
        props.pair(tinymq::kUserProperty, tinymq::Bytes("unit"), tinymq::Bytes("C"));
        props.u32(tinymq::kMessageExpiryInterval, 60);  // en: useless after 60 s / ja: 60 秒過ぎたら要らない
        mqtt.publish("tinymq/v5", (const uint8_t *)"21.5", 4, 0, false, props.result());
    }
}
