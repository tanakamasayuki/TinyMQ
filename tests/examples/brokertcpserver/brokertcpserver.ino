// Generated from examples/Broker/BrokerTcpServer/BrokerTcpServer.ino by tests/tools/sync_examples.py:
// do not edit. Settings come from tests/.env (build_config.toml).
#ifndef WIFI_SSID
#define WIFI_SSID ""
#define WIFI_PASSWORD ""
#endif
#ifndef HOST_IP
#define HOST_IP ""
#endif
#define PC_IP (sizeof(HOST_IP) > 1 ? HOST_IP : "127.0.0.1")
// en: The broker over the core's own TCP server class, for networks without lwIP (W5500 and the like).
// ja: コアの TCP サーバーのクラスで受けるブローカー。lwIP を使わないネットワーク(W5500 など)向け。
#include "BoardNetwork.h"
#include <TinyMQ.h>

// en: Your Wi-Fi (not used on Ethernet boards).
// ja: 自分の Wi-Fi(Ethernet のボードでは使わない)。
static const char *kWifiSsid = WIFI_SSID;
static const char *kWifiPass = WIFI_PASSWORD;

// en: Any server class with accept() or available() will do: WiFiServer, NetworkServer, EthernetServer ...
// ja: accept() か available() のあるサーバーなら何でもよい。WiFiServer、NetworkServer、EthernetServer など。
WiFiServer server(1883);
TinyMQTcpListener<WiFiServer> tcp(server);
TinyMQBroker broker;

void setup()
{
    Serial.begin(115200);
    for (uint32_t t = millis(); !Serial.available() && millis() - t < 60000;)
        delay(10);  // until the test sends a byte: its serial monitor may attach late
    while (Serial.available())
        Serial.read();
    delay(500);
    Serial.println("TinyMQ BrokerTcpServer");
    Serial.print("Broker at ");
    Serial.println(networkBegin(kWifiSsid, kWifiPass));

    broker.begin();
    server.begin();
    broker.addListener(tcp);
}

void loop()
{
    broker.update();
}
