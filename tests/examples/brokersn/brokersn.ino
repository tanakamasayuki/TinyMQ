// Generated from examples/Broker/BrokerSn/BrokerSn.ino by tests/tools/sync_examples.py:
// do not edit. Settings come from tests/.env (build_config.toml).
#ifndef WIFI_SSID
#define WIFI_SSID ""
#define WIFI_PASSWORD ""
#endif
#ifndef HOST_IP
#define HOST_IP ""
#endif
#define PC_IP (sizeof(HOST_IP) > 1 ? HOST_IP : "127.0.0.1")
// en: Let small devices in: an MQTT-SN gateway (UDP) beside the usual MQTT (TCP).
// ja: 小さな機器も参加させる。ふつうの MQTT(TCP)の横に、MQTT-SN のゲートウェイ(UDP)を開く。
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
NetworkUDP udp;
TinyMQSnListener sn(udp);  // en: MQTT-SN comes in here / ja: MQTT-SN の受け口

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
    Serial.println("TinyMQ BrokerSn");
    Serial.print("Broker at ");
    Serial.println(networkBegin(kWifiSsid, kWifiPass));

    broker.begin();
    tcp.begin();
    broker.addListener(tcp);

    udp.begin(1884);
    // en: Topic number 1 means "sensors/temperature": devices can send it without connecting.
    // ja: 番号 1 は "sensors/temperature" のこと。機器は接続しないでこの番号に送れる。
    sn.addPredefinedTopic(1, "sensors/temperature");
    broker.addListener(sn);

    // en: Show everything, whichever way it came.
    // ja: どちらから来たものも、すべて表示する。
    broker.onMessage(onMessage);
    broker.subscribe("#");
}

void loop()
{
    broker.update();
}
