// en: Subscribe: print what arrives on "tinymq/#", and switch the LED with "tinymq/led".
// ja: subscribe する。"tinymq/#" に届いたものを表示し、"tinymq/led" で LED を切り替える。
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

static void onMessage(const tinymq::Message &m, void *)
{
    Serial.print(m.topic);
    Serial.print(" = ");
    Serial.write(m.payload, m.payloadLen);  // en: not NUL-terminated / ja: 終端の NUL はない
    Serial.println();

    if (strcmp(m.topic, "tinymq/led") == 0) {
        bool on = tinymq::Bytes(m.payload, m.payloadLen).equals("on");
#ifdef LED_BUILTIN
        digitalWrite(LED_BUILTIN, on ? HIGH : LOW);
#endif
        Serial.println(on ? "LED on" : "LED off");
    }
}

// en: Runs at every connection, so the subscription is there after a reconnect too.
// ja: つながるたびに呼ばれるので、つなぎ直した後も購読が残る。
static void onConnect(uint8_t reason, bool, void *)
{
    if (reason != tinymq::kSuccess)
        return;
    mqtt.subscribe("tinymq/#");
    Serial.println("subscribed");
}

void setup()
{
    Serial.begin(115200);
    delay(500);
    Serial.println("TinyMQ ClientSubscribe");
    Serial.print("Address: ");
    Serial.println(networkBegin(kWifiSsid, kWifiPass));
#ifdef LED_BUILTIN
    pinMode(LED_BUILTIN, OUTPUT);
#endif

    mqtt.setServer(kBroker, 1883);
    mqtt.setClientId("tinymq-subscribe");
    mqtt.setReconnectInterval(5000);  // en: try again every 5 s / ja: つながらなければ 5 秒ごとにやり直す
    mqtt.onMessage(onMessage);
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
