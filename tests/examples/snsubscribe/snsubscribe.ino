// Generated from examples/MqttSn/SnSubscribe/SnSubscribe.ino by tests/tools/sync_examples.py:
// do not edit. Settings come from tests/.env (build_config.toml).
#ifndef WIFI_SSID
#define WIFI_SSID ""
#define WIFI_PASSWORD ""
#endif
#ifndef HOST_IP
#define HOST_IP ""
#endif
#define PC_IP (sizeof(HOST_IP) > 1 ? HOST_IP : "127.0.0.1")
// en: Connect with MQTT-SN: any topic name, confirmed delivery, and messages in both directions.
// ja: MQTT-SN で接続する。好きなトピック名、確認付きの送信、両方向のやり取りができる。
#include "BoardNetwork.h"
#include <TinyMQ.h>

// en: Your Wi-Fi (not used on Ethernet boards).
// ja: 自分の Wi-Fi(Ethernet のボードでは使わない)。
static const char *kWifiSsid = WIFI_SSID;
static const char *kWifiPass = WIFI_PASSWORD;

// en: The MQTT-SN gateway: a board running BrokerSn.
// ja: MQTT-SN のゲートウェイ。BrokerSn を動かすボード。
static const IPAddress kGateway = [] { IPAddress a; a.fromString(PC_IP); return a; }();

NetworkUDP udp;
TinyMQClientSn sn(udp);

static void onMessage(const tinymq::SnMessage &m, void *)
{
    Serial.print(m.topic ? m.topic : "?");
    Serial.print(" = ");
    Serial.write(m.payload, m.payloadLen);
    Serial.println();
}

static void connect()
{
    if (sn.connect() && sn.subscribe("cmd/#", 1) >= 0)
        Serial.println("connected");
    else
        Serial.println("no gateway");
}

void setup()
{
    Serial.begin(115200);
    for (uint32_t t = millis(); !Serial.available() && millis() - t < 60000;)
        delay(10);  // until the test sends a byte: its serial monitor may attach late
    while (Serial.available())
        Serial.read();
    delay(500);
    Serial.println("TinyMQ SnSubscribe");
    Serial.print("Address: ");
    Serial.println(networkBegin(kWifiSsid, kWifiPass));

    udp.begin(0);
    sn.setGateway(kGateway, 1884);
    sn.setClientId("tinymq-sn");
    sn.setKeepAlive(30);
    sn.setRetry(2000, 3);  // en: wait 2 s, resend 3 times / ja: 2 秒待ち、3 回まで送り直す
    sn.onMessage(onMessage);
    connect();
}

void loop()
{
    sn.update();

    static uint32_t last = 0;
    if (millis() - last >= 10000) {
        last = millis();
        if (!sn.connected()) {
            connect();
        } else {
            char text[16];
            snprintf(text, sizeof(text), "%lu", (unsigned long)(millis() / 1000));
            sn.publish("sensors/uptime", text, 1);
        }
    }
}
