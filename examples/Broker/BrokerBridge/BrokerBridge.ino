// en: A bridge: share some topics of this board's broker with another broker upstream.
// ja: ブリッジ。このボードのブローカーのトピックの一部を、上流の別のブローカーと共有する。
#include "BoardNetwork.h"
#include <TinyMQ.h>

// en: Your Wi-Fi (not used on Ethernet boards).
// ja: 自分の Wi-Fi(Ethernet のボードでは使わない)。
static const char *kWifiSsid = "your-ssid";
static const char *kWifiPass = "your-passphrase";

// en: The upstream broker (a PC, a server, the cloud).
// ja: 上流のブローカー(PC、サーバー、クラウド)。
static const char *kUpstream = "broker.example.com";

TinyMQBroker broker;
TinyMQLwipListener tcp(1883);
NetworkClient upstream;
TinyMQBridge bridge(upstream);

void setup()
{
    Serial.begin(115200);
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
