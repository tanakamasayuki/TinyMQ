// Generated from examples/Client/ClientRetain/ClientRetain.ino by tests/tools/sync_examples.py:
// do not edit. Settings come from tests/.env (build_config.toml).
#ifndef WIFI_SSID
#define WIFI_SSID ""
#define WIFI_PASSWORD ""
#endif
#ifndef HOST_IP
#define HOST_IP ""
#endif
#define PC_IP (sizeof(HOST_IP) > 1 ? HOST_IP : "127.0.0.1")
// en: Retained messages: the broker keeps the last value and hands it to whoever subscribes later.
// ja: retain。ブローカーが最後の値を覚えておき、後から購読した相手にもすぐ渡す。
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
    // en: m.retain: a stored value, not one published just now.
    // ja: m.retain が真なら、いま送られたものではなく、覚えてあった値。
    Serial.print(m.retain ? "stored: " : "new:    ");
    Serial.write(m.payload, m.payloadLen);
    Serial.println();
}

static void onConnect(uint8_t reason, bool, void *)
{
    if (reason == tinymq::kSuccess)
        mqtt.subscribe("tinymq/setting");
}

void setup()
{
    Serial.begin(115200);
    for (uint32_t t = millis(); !Serial.available() && millis() - t < 60000;)
        delay(10);  // until the test sends a byte: its serial monitor may attach late
    while (Serial.available())
        Serial.read();
    delay(500);
    Serial.println("TinyMQ ClientRetain");
    Serial.print("Address: ");
    Serial.println(networkBegin(kWifiSsid, kWifiPass));

    mqtt.setServer(kBroker, 1883);
    mqtt.setClientId("tinymq-retain");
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
    if (mqtt.connected() && millis() - last >= 10000) {
        last = millis();
        char text[24];
        snprintf(text, sizeof(text), "saved at %lu s", (unsigned long)(millis() / 1000));
        mqtt.publish("tinymq/setting", text, 1, true);  // en: true: retain / ja: true が retain
    }
}
