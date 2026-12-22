// en: Publish: send a number to the broker every 5 seconds.
// ja: publish する。5 秒ごとに数をブローカーへ送る。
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

void setup()
{
    Serial.begin(115200);
    delay(500);
    Serial.println("TinyMQ ClientPublish");
    Serial.print("Address: ");
    Serial.println(networkBegin(kWifiSsid, kWifiPass));

    mqtt.setServer(kBroker, 1883);
    mqtt.setClientId("tinymq-publish");  // en: unique on the broker / ja: ブローカーの中で重ならない名前
    mqtt.setReconnectInterval(5000);  // en: try again every 5 s / ja: つながらなければ 5 秒ごとにやり直す
    if (!mqtt.connect()) {
        Serial.print("not connected, reason 0x");
        Serial.println(mqtt.lastReason(), HEX);
    }
}

void loop()
{
    mqtt.update();  // en: always, and often / ja: 必ず、何度も呼ぶ

    static uint32_t last = 0;
    static uint32_t count = 0;
    if (mqtt.connected() && millis() - last >= 5000) {
        last = millis();
        char text[16];
        snprintf(text, sizeof(text), "%lu", (unsigned long)count++);
        mqtt.publish("tinymq/count", text);
        Serial.print("sent ");
        Serial.println(text);
    }
}
