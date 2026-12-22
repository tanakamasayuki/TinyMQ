// Generated from examples/Client/ClientSubscribe/ClientSubscribe.ino by tests/tools/sync_examples.py:
// do not edit. Settings come from tests/.env (build_config.toml).
#ifndef WIFI_SSID
#define WIFI_SSID ""
#define WIFI_PASSWORD ""
#endif
#ifndef HOST_IP
#define HOST_IP ""
#endif
#define PC_IP (sizeof(HOST_IP) > 1 ? HOST_IP : "127.0.0.1")
// en: Subscribe: print what arrives on "tinymq/#", and switch the LED with "tinymq/led".
// ja: subscribe する。"tinymq/#" に届いたものを表示し、"tinymq/led" で LED を切り替える。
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
    Serial.write(m.payload, m.payloadLen);  // en: not NUL-terminated / ja: 終端の NUL はない
    Serial.println();

    if (strcmp(m.topic, "tinymq/led") == 0) {
        bool on = tinymq::Bytes(m.payload, m.payloadLen).equals("on");
#ifdef LED_BUILTIN
        digitalWrite(LED_BUILTIN, on ? HIGH : LOW);
#endif
        Serial.println(on ? "LED on" : "LED off");
    }
}

// en: Runs at every connection, so the subscription is there after a reconnect too.
// ja: つながるたびに呼ばれるので、つなぎ直した後も購読が残る。
static void onConnect(uint8_t reason, bool, void *)
{
    if (reason != tinymq::kSuccess)
        return;
    mqtt.subscribe("tinymq/#");
    Serial.println("subscribed");
}

void setup()
{
    Serial.begin(115200);
    for (uint32_t t = millis(); !Serial.available() && millis() - t < 60000;)
        delay(10);  // until the test sends a byte: its serial monitor may attach late
    while (Serial.available())
        Serial.read();
    delay(500);
    Serial.println("TinyMQ ClientSubscribe");
    Serial.print("Address: ");
    Serial.println(networkBegin(kWifiSsid, kWifiPass));
#ifdef LED_BUILTIN
    pinMode(LED_BUILTIN, OUTPUT);
#endif

    mqtt.setServer(kBroker, 1883);
    mqtt.setClientId("tinymq-subscribe");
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
}
