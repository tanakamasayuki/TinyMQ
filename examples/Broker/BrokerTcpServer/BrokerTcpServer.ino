// en: The broker over the core's own TCP server class, for networks without lwIP (W5500 and the like).
// ja: コアの TCP サーバーのクラスで受けるブローカー。lwIP を使わないネットワーク(W5500 など)向け。
#include "BoardNetwork.h"
#include <TinyMQ.h>

// en: Your Wi-Fi (not used on Ethernet boards).
// ja: 自分の Wi-Fi(Ethernet のボードでは使わない)。
static const char *kWifiSsid = "your-ssid";
static const char *kWifiPass = "your-passphrase";

// en: Any server class with accept() or available() will do: WiFiServer, NetworkServer, EthernetServer ...
// ja: accept() か available() のあるサーバーなら何でもよい。WiFiServer、NetworkServer、EthernetServer など。
WiFiServer server(1883);
TinyMQTcpListener<WiFiServer> tcp(server);
TinyMQBroker broker;

void setup()
{
    Serial.begin(115200);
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
