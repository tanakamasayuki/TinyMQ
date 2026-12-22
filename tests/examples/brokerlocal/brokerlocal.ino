// Generated from examples/Broker/BrokerLocal/BrokerLocal.ino by tests/tools/sync_examples.py:
// do not edit. Settings come from tests/.env (build_config.toml).
#ifndef WIFI_SSID
#define WIFI_SSID ""
#define WIFI_PASSWORD ""
#endif
#ifndef HOST_IP
#define HOST_IP ""
#endif
#define PC_IP (sizeof(HOST_IP) > 1 ? HOST_IP : "127.0.0.1")
// en: The sketch as a client of its own broker: it receives "sensors/#" and publishes "board/uptime".
// ja: スケッチ自身も、自分のブローカーのクライアントになる。"sensors/#" を受け取り、"board/uptime" を送る。
#include "BoardNetwork.h"
#include <TinyMQ.h>

// en: Your Wi-Fi (not used on Ethernet boards).
// ja: 自分の Wi-Fi(Ethernet のボードでは使わない)。
static const char *kWifiSsid = WIFI_SSID;
static const char *kWifiPass = WIFI_PASSWORD;

TinyMQBroker broker;
#ifdef TINYMQ_HAS_LWIP
TinyMQLwipListener tcp(1883);
#else
WiFiServer tcpServer(1883);
struct HostListener : TinyMQTcpListener<WiFiServer> {
    HostListener() : TinyMQTcpListener<WiFiServer>(tcpServer) {}
    void begin() { tcpServer.begin(); }
} tcp;
#endif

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
    for (uint32_t t = millis(); !Serial.available() && millis() - t < 60000;)
        delay(10);  // until the test sends a byte: its serial monitor may attach late
    while (Serial.available())
        Serial.read();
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
