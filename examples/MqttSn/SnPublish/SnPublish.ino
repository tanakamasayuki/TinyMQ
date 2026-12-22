// en: Just send: MQTT-SN over UDP without connecting (QoS -1), the smallest way to report a value.
// ja: 送るだけ。MQTT-SN なら、UDP で接続もせずに値を送れる(QoS -1)。いちばん小さく済む方法。
#include "BoardNetwork.h"
#include <TinyMQ.h>

// en: Your Wi-Fi (not used on Ethernet boards).
// ja: 自分の Wi-Fi(Ethernet のボードでは使わない)。
static const char *kWifiSsid = "your-ssid";
static const char *kWifiPass = "your-passphrase";

// en: The MQTT-SN gateway: a board running BrokerSn.
// ja: MQTT-SN のゲートウェイ。BrokerSn を動かすボード。
static const IPAddress kGateway(192, 168, 1, 20);

NetworkUDP udp;
TinyMQClientSn sn(udp);

void setup()
{
    Serial.begin(115200);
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
