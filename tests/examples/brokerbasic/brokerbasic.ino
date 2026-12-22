// Generated from examples/Broker/BrokerBasic/BrokerBasic.ino by tests/tools/sync_examples.py:
// do not edit. Settings come from tests/.env (build_config.toml).
#ifndef WIFI_SSID
#define WIFI_SSID ""
#define WIFI_PASSWORD ""
#endif
#ifndef HOST_IP
#define HOST_IP ""
#endif
#define PC_IP (sizeof(HOST_IP) > 1 ? HOST_IP : "127.0.0.1")
// en: A broker: this board passes messages between the clients that connect to it.
// ja: ブローカー。つないできたクライアントの間で、このボードがメッセージを仲立ちする。
#include "BoardNetwork.h"
#include <TinyMQ.h>

// en: Your Wi-Fi (not used on Ethernet boards).
// ja: 自分の Wi-Fi(Ethernet のボードでは使わない)。
static const char *kWifiSsid = WIFI_SSID;
static const char *kWifiPass = WIFI_PASSWORD;

TinyMQBroker broker;           // en: the broker itself / ja: ブローカー本体
#ifdef TINYMQ_HAS_LWIP
TinyMQLwipListener tcp(1883);
#else
WiFiServer tcpServer(1883);
struct HostListener : TinyMQTcpListener<WiFiServer> {
    HostListener() : TinyMQTcpListener<WiFiServer>(tcpServer) {}
    void begin() { tcpServer.begin(); }
} tcp;
#endif  // en: where clients come in / ja: クライアントの受け口

static void onClient(tinymq::Bytes id, bool connected, void *)
{
    Serial.print(connected ? "in:  " : "out: ");
    Serial.write(id.data, id.len);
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
    Serial.println("TinyMQ BrokerBasic");
    Serial.print("Broker at ");
    Serial.println(networkBegin(kWifiSsid, kWifiPass));

    broker.begin();
    tcp.begin();
    broker.addListener(tcp);
    broker.onClient(onClient);
}

void loop()
{
    broker.update();  // en: everything happens here / ja: 仕事はすべてこの中でする
}
