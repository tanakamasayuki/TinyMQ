// Generated from examples/Broker/BrokerAuth/BrokerAuth.ino by tests/tools/sync_examples.py:
// do not edit. Settings come from tests/.env (build_config.toml).
#ifndef WIFI_SSID
#define WIFI_SSID ""
#define WIFI_PASSWORD ""
#endif
#ifndef HOST_IP
#define HOST_IP ""
#endif
#define PC_IP (sizeof(HOST_IP) > 1 ? HOST_IP : "127.0.0.1")
// en: Who may connect, and who may do what: users, and a rule for each topic.
// ja: 誰がつないでよいか、何をしてよいか。ユーザと、トピックごとの決まりを付ける。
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

// en: Who may connect. Returns kSuccess, or the reason to refuse.
// ja: 誰がつないでよいか。kSuccess か、断る理由を返す。
static uint8_t onAuthenticate(const tinymq::ConnectInfo &c, void *)
{
    if (c.username.equals("admin") && c.password.equals("admin-password"))
        return tinymq::kSuccess;
    if (c.username.equals("sensor") && c.password.equals("sensor-password"))
        return tinymq::kSuccess;
    Serial.println("refused a login");
    return tinymq::kBadUserNameOrPassword;
}

// en: What each user may do. "admin": everything. "sensor": only publish below "sensors/".
// ja: ユーザごとに許すこと。"admin" は何でも、"sensor" は "sensors/" の下への publish だけ。
static bool onAuthorize(tinymq::Bytes, tinymq::Bytes user, tinymq::Bytes topic, bool subscribe, void *)
{
    if (user.equals("admin"))
        return true;
    return !subscribe && topic.len > 8 && memcmp(topic.data, "sensors/", 8) == 0;
}

void setup()
{
    Serial.begin(115200);
    for (uint32_t t = millis(); !Serial.available() && millis() - t < 60000;)
        delay(10);  // until the test sends a byte: its serial monitor may attach late
    while (Serial.available())
        Serial.read();
    delay(500);
    Serial.println("TinyMQ BrokerAuth");
    Serial.print("Broker at ");
    Serial.println(networkBegin(kWifiSsid, kWifiPass));

    broker.onAuthenticate(onAuthenticate);
    broker.onAuthorize(onAuthorize);
    broker.begin();
    tcp.begin();
    broker.addListener(tcp);
}

void loop()
{
    broker.update();
}
