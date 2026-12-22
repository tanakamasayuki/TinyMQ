// en: The sketch as a client of its own broker: it receives "sensors/#" and publishes "board/uptime".
// ja: スケッチ自身も、自分のブローカーのクライアントになる。"sensors/#" を受け取り、"board/uptime" を送る。
#include "BoardNetwork.h"
#include <TinyMQ.h>

// en: Your Wi-Fi (not used on Ethernet boards).
// ja: 自分の Wi-Fi(Ethernet のボードでは使わない)。
static const char *kWifiSsid = "your-ssid";
static const char *kWifiPass = "your-passphrase";

TinyMQBroker broker;
TinyMQLwipListener tcp(1883);

static void onMessage(const tinymq::Message &m, void *)
{
    Serial.print(m.topic);
    Serial.print(" = ");
    Serial.write(m.payload, m.payloadLen);
    Serial.println();
}

void setup()
{
    Serial.begin(115200);
    delay(500);
    Serial.println("TinyMQ BrokerLocal");
    Serial.print("Broker at ");
    Serial.println(networkBegin(kWifiSsid, kWifiPass));

    broker.begin();
    tcp.begin();
    broker.addListener(tcp);

    // en: No network and no TinyMQClient: these work inside the broker.
    // ja: ネットワークも TinyMQClient も使わない。ブローカーの中で済む。
    broker.onMessage(onMessage);
    broker.subscribe("sensors/#");
}

void loop()
{
    broker.update();

    static uint32_t last = 0;
    if (millis() - last >= 5000) {
        last = millis();
        char text[16];
        snprintf(text, sizeof(text), "%lu", (unsigned long)(millis() / 1000));
        broker.publish("board/uptime", text, 0, true);
    }
}
