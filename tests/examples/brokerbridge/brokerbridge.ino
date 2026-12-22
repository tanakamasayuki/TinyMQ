// Generated from examples/Broker/BrokerBridge/BrokerBridge.ino by tests/tools/sync_examples.py:
// do not edit. Settings come from tests/.env (build_config.toml).
#ifndef WIFI_SSID
#define WIFI_SSID ""
#define WIFI_PASSWORD ""
#endif
#ifndef HOST_IP
#define HOST_IP ""
#endif
#define PC_IP (sizeof(HOST_IP) > 1 ? HOST_IP : "127.0.0.1")
// en: A bridge: share some topics of this board's broker with another broker upstream.
// ja: ブリッジ。このボードのブローカーのトピックの一部を、上流の別のブローカーと共有する。
#include "BoardNetwork.h"
#include <TinyMQ.h>

// en: Your Wi-Fi (not used on Ethernet boards).
// ja: 自分の Wi-Fi(Ethernet のボードでは使わない)。
static const char *kWifiSsid = WIFI_SSID;
static const char *kWifiPass = WIFI_PASSWORD;

// en: The upstream broker (a PC, a server, the cloud).
// ja: 上流のブローカー(PC、サーバー、クラウド)。
static const char *kUpstream = PC_IP;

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
NetworkClient upstream;
TinyMQBridge bridge(upstream);

void setup()
{
    Serial.begin(115200);
    for (uint32_t t = millis(); !Serial.available() && millis() - t < 60000;)
        delay(10);  // until the test sends a byte: its serial monitor may attach late
    while (Serial.available())
        Serial.read();
    delay(500);
    Serial.println("TinyMQ BrokerBridge");
    Serial.print("Broker at ");
    Serial.println(networkBegin(kWifiSsid, kWifiPass));

    bridge.client().setServer(kUpstream, 1883);
    bridge.client().setClientId("tinymq-bridge");
    // en: "sensors/x" here goes up as "site1/sensors/x"; "site1/cmd/x" there comes down as "cmd/x".
    // ja: ここの "sensors/x" は "site1/sensors/x" として上へ、上の "site1/cmd/x" は "cmd/x" として下へ。
    bridge.addTopic("sensors/#", TinyMQBridge::kOut, 1, "", "site1/");
    bridge.addTopic("cmd/#", TinyMQBridge::kIn, 1, "", "site1/");

    broker.begin();
    tcp.begin();
    broker.addListener(tcp);
    broker.addListener(bridge);
}

void loop()
{
    broker.update();

    static bool up = false;
    if (bridge.connected() != up) {
        up = bridge.connected();
        Serial.println(up ? "upstream up" : "upstream down");
    }
}
