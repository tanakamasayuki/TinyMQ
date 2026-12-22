// Generated from examples/MqttSn/SnPublish/SnPublish.ino by tests/tools/sync_examples.py:
// do not edit. Settings come from tests/.env (build_config.toml).
#ifndef WIFI_SSID
#define WIFI_SSID ""
#define WIFI_PASSWORD ""
#endif
#ifndef HOST_IP
#define HOST_IP ""
#endif
#define PC_IP (sizeof(HOST_IP) > 1 ? HOST_IP : "127.0.0.1")
// en: Just send: MQTT-SN over UDP without connecting (QoS -1), the smallest way to report a value.
// ja: 送るだけ。MQTT-SN なら、UDP で接続もせずに値を送れる(QoS -1)。いちばん小さく済む方法。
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

void setup()
{
    Serial.begin(115200);
    for (uint32_t t = millis(); !Serial.available() && millis() - t < 60000;)
        delay(10);  // until the test sends a byte: its serial monitor may attach late
    while (Serial.available())
        Serial.read();
    delay(500);
    Serial.println("TinyMQ SnPublish");
    Serial.print("Address: ");
    Serial.println(networkBegin(kWifiSsid, kWifiPass));

    udp.begin(0);  // en: any local port / ja: 自分側のポートは何でもよい
    sn.setGateway(kGateway, 1884);
}

void loop()
{
    static uint32_t last = 0;
    if (millis() - last >= 5000) {
        last = millis();
        char text[16];
        snprintf(text, sizeof(text), "%lu", (unsigned long)(millis() / 1000));
        // en: By a number agreed with the gateway: BrokerSn has 1 = "sensors/temperature".
        // ja: ゲートウェイと決めておいた番号で送る。BrokerSn では 1 が "sensors/temperature"。
        sn.publishPredefined(1, "21.5");
        // en: Or by a topic name of exactly two characters.
        // ja: または、ちょうど 2 文字のトピック名で送る。
        sn.publishShort("up", text);
        Serial.println("sent");
    }
}
