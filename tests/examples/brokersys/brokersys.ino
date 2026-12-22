// Generated from examples/Broker/BrokerSys/BrokerSys.ino by tests/tools/sync_examples.py:
// do not edit. Settings come from tests/.env (build_config.toml).
#ifndef WIFI_SSID
#define WIFI_SSID ""
#define WIFI_PASSWORD ""
#endif
#ifndef HOST_IP
#define HOST_IP ""
#endif
#define PC_IP (sizeof(HOST_IP) > 1 ? HOST_IP : "127.0.0.1")
// en: How the broker is doing: numbers on the serial port, and on "$SYS/broker/..." for any client.
// ja: ブローカーの様子を見る。シリアルに数を出し、"$SYS/broker/..." でクライアントにも知らせる。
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

void setup()
{
    Serial.begin(115200);
    for (uint32_t t = millis(); !Serial.available() && millis() - t < 60000;)
        delay(10);  // until the test sends a byte: its serial monitor may attach late
    while (Serial.available())
        Serial.read();
    delay(500);
    Serial.println("TinyMQ BrokerSys");
    Serial.print("Broker at ");
    Serial.println(networkBegin(kWifiSsid, kWifiPass));

    broker.begin();
    tcp.begin();
    broker.addListener(tcp);
    broker.setSysInterval(10);  // en: publish $SYS every 10 s (default: never) / ja: 10 秒ごとに $SYS を出す(既定は出さない)
}

void loop()
{
    broker.update();

    static uint32_t last = 0;
    if (millis() - last >= 10000) {
        last = millis();
        Serial.print("clients ");
        Serial.print(broker.clients());
        Serial.print(", subscriptions ");
        Serial.print(broker.subscriptions());
        Serial.print(", retained ");
        Serial.print(broker.retained());
        Serial.print(", pool ");
        Serial.print(broker.poolUsed());
        Serial.print("/");
        Serial.print(broker.poolCapacity());
        // en: messages lost because a queue or the pool was full
        // ja: キューやプールが一杯で捨てたメッセージ
        Serial.print(", dropped ");
        Serial.println(broker.droppedMessages());
    }
}
