// en: Encryption: connect with TLS. TinyMQClient takes any Arduino Client, so only the socket changes.
// ja: 暗号化。TLS でつなぐ。TinyMQClient はどの Arduino Client でも使えるので、変わるのは通信路だけ。
#include "BoardNetwork.h"
#include <WiFiClientSecure.h>
#include <time.h>
#include <TinyMQ.h>

// en: Your Wi-Fi (not used on Ethernet boards).
// ja: 自分の Wi-Fi(Ethernet のボードでは使わない)。
static const char *kWifiSsid = "your-ssid";
static const char *kWifiPass = "your-passphrase";

// en: The broker's name or address: it must accept TLS (port 8883).
// ja: ブローカーの名前かアドレス。TLS(8883 番)を受け付けるもの。
static const char *kBroker = "broker.example.com";

// en: The certificate (PEM) of the authority that signed the broker's.
// ja: ブローカーの証明書に署名した認証局の証明書(PEM)。
static const char *kRootCa = R"(
-----BEGIN CERTIFICATE-----
paste yours here
-----END CERTIFICATE-----
)";

WiFiClientSecure net;
TinyMQClient mqtt(net);

void setup()
{
    Serial.begin(115200);
    delay(500);
    Serial.println("TinyMQ ClientTls");
    Serial.print("Address: ");
    Serial.println(networkBegin(kWifiSsid, kWifiPass));

    // en: Certificates have dates, so set the clock first.
    // ja: 証明書には期限があるので、先に時計を合わせる。
    configTime(0, 0, "pool.ntp.org", "time.nist.gov");
    while (time(nullptr) < 1700000000)
        delay(200);

    net.setCACert(kRootCa);
    mqtt.setServer(kBroker, 8883);  // en: a name, as in the certificate / ja: 証明書にあるとおりの名前
    mqtt.setClientId("tinymq-tls");
    mqtt.setReconnectInterval(5000);  // en: try again every 5 s / ja: つながらなければ 5 秒ごとにやり直す
    if (!mqtt.connect()) {
        Serial.print("not connected, reason 0x");
        Serial.println(mqtt.lastReason(), HEX);
    } else {
        Serial.println("connected with TLS");
    }
}

void loop()
{
    mqtt.update();
}
