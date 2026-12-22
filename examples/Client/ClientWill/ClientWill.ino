// en: Last will: the broker announces "offline" for a board that vanished.
// ja: will(遺言)。ボードが黙って消えたら、ブローカーが代わりに "offline" を知らせる。
#include "BoardNetwork.h"
#include <TinyMQ.h>

// en: Your Wi-Fi (not used on Ethernet boards).
// ja: 自分の Wi-Fi(Ethernet のボードでは使わない)。
static const char *kWifiSsid = "your-ssid";
static const char *kWifiPass = "your-passphrase";

// en: The broker's name or address: a PC running mosquitto, or a board running BrokerBasic.
// ja: ブローカーの名前かアドレス。mosquitto を動かす PC や、BrokerBasic を動かすボード。
static const char *kBroker = "192.168.1.10";

NetworkClient net;
TinyMQClient mqtt(net);

static void onConnect(uint8_t reason, bool, void *)
{
    if (reason != tinymq::kSuccess)
        return;
    mqtt.publish("tinymq/status", "online", 1, true);
    Serial.println("online");
}

void setup()
{
    Serial.begin(115200);
    delay(500);
    Serial.println("TinyMQ ClientWill");
    Serial.print("Address: ");
    Serial.println(networkBegin(kWifiSsid, kWifiPass));

    mqtt.setServer(kBroker, 1883);
    mqtt.setClientId("tinymq-will");
    // en: Given to the broker when connecting; sent by the broker if we stop answering.
    // ja: 接続するときにブローカーへ預けておく。返事がなくなったら、ブローカーが送る。
    mqtt.setWill("tinymq/status", "offline", 1, true);
    mqtt.setKeepAlive(10);  // en: missed for 15 s: we are gone / ja: 15 秒連絡がなければ、消えたとみなされる
    mqtt.setReconnectInterval(5000);  // en: try again every 5 s / ja: つながらなければ 5 秒ごとにやり直す
    mqtt.onConnect(onConnect);
    if (!mqtt.connect()) {
        Serial.print("not connected, reason 0x");
        Serial.println(mqtt.lastReason(), HEX);
    }
}

void loop()
{
    mqtt.update();
}
