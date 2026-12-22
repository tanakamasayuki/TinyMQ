// en: Who may connect, and who may do what: users, and a rule for each topic.
// ja: 誰がつないでよいか、何をしてよいか。ユーザと、トピックごとの決まりを付ける。
#include "BoardNetwork.h"
#include <TinyMQ.h>

// en: Your Wi-Fi (not used on Ethernet boards).
// ja: 自分の Wi-Fi(Ethernet のボードでは使わない)。
static const char *kWifiSsid = "your-ssid";
static const char *kWifiPass = "your-passphrase";

TinyMQBroker broker;
TinyMQLwipListener tcp(1883);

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
