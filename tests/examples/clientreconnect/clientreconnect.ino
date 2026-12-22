// Generated from examples/Client/ClientReconnect/ClientReconnect.ino by tests/tools/sync_examples.py:
// do not edit. Settings come from tests/.env (build_config.toml).
#ifndef WIFI_SSID
#define WIFI_SSID ""
#define WIFI_PASSWORD ""
#endif
#ifndef HOST_IP
#define HOST_IP ""
#endif
#define PC_IP (sizeof(HOST_IP) > 1 ? HOST_IP : "127.0.0.1")
// en: Stay connected: notice a lost connection, say why, and connect again without blocking loop().
// ja: つながり続ける。切れたことに気づいて理由を表示し、loop() を長く止めずにつなぎ直す。
#include "BoardNetwork.h"
#include <TinyMQ.h>

// en: Your Wi-Fi (not used on Ethernet boards).
// ja: 自分の Wi-Fi(Ethernet のボードでは使わない)。
static const char *kWifiSsid = WIFI_SSID;
static const char *kWifiPass = WIFI_PASSWORD;

// en: The broker's name or address: a PC running mosquitto, or a board running BrokerBasic.
// ja: ブローカーの名前かアドレス。mosquitto を動かす PC や、BrokerBasic を動かすボード。
static const char *kBroker = PC_IP;

NetworkClient net;
TinyMQClient mqtt(net);

static void onConnect(uint8_t reason, bool, void *)
{
    if (reason != tinymq::kSuccess) {
        Serial.print("refused, reason 0x");
        Serial.println(reason, HEX);
        return;
    }
    // en: A new session starts empty, so subscribe here and not in setup().
    // ja: 新しいセッションは空で始まるので、setup() ではなくここで購読する。
    mqtt.subscribe("tinymq/cmd");
    Serial.println("connected");
}

static void onDisconnect(uint8_t reason, void *)
{
    Serial.print("disconnected, reason 0x");
    Serial.println(reason, HEX);
}

void setup()
{
    Serial.begin(115200);
    for (uint32_t t = millis(); !Serial.available() && millis() - t < 60000;)
        delay(10);  // until the test sends a byte: its serial monitor may attach late
    while (Serial.available())
        Serial.read();
    delay(500);
    Serial.println("TinyMQ ClientReconnect");
    Serial.print("Address: ");
    Serial.println(networkBegin(kWifiSsid, kWifiPass));

    mqtt.setServer(kBroker, 1883);
    mqtt.setClientId("tinymq-reconnect");
    mqtt.setKeepAlive(15);            // en: notice a dead link in 15 to 30 s / ja: 切れた経路に 15 〜 30 秒で気づく
    mqtt.setReconnectInterval(5000);  // en: 0 (the default) never retries / ja: 0(既定)ではつなぎ直さない
    mqtt.onConnect(onConnect);
    mqtt.onDisconnect(onDisconnect);
    mqtt.connectAsync();              // en: does not wait for the broker's answer / ja: ブローカーの返事を待たない
}

void loop()
{
    mqtt.update();
    // en: Your own work goes on here, connected or not.
    // ja: 自分の処理はここに書く。つながっていなくても動き続ける。
}
