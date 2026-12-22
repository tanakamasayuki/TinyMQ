// Generated from examples/Client/ClientAuth/ClientAuth.ino by tests/tools/sync_examples.py:
// do not edit. Settings come from tests/.env (build_config.toml).
#ifndef WIFI_SSID
#define WIFI_SSID ""
#define WIFI_PASSWORD ""
#endif
#ifndef HOST_IP
#define HOST_IP ""
#endif
#define PC_IP (sizeof(HOST_IP) > 1 ? HOST_IP : "127.0.0.1")
// en: Log in: connect to a broker that asks for a user name and password.
// ja: ログインする。ユーザ名とパスワードを求めるブローカーにつなぐ。
#include "BoardNetwork.h"
#include <TinyMQ.h>

// en: Your Wi-Fi (not used on Ethernet boards).
// ja: 自分の Wi-Fi(Ethernet のボードでは使わない)。
static const char *kWifiSsid = WIFI_SSID;
static const char *kWifiPass = WIFI_PASSWORD;

// en: The broker's name or address: a PC running mosquitto, or a board running BrokerBasic.
// ja: ブローカーの名前かアドレス。mosquitto を動かす PC や、BrokerBasic を動かすボード。
static const char *kBroker = PC_IP;
static const char *kUser = "user";
static const char *kPassword = "password";

NetworkClient net;
TinyMQClient mqtt(net);

void setup()
{
    Serial.begin(115200);
    for (uint32_t t = millis(); !Serial.available() && millis() - t < 60000;)
        delay(10);  // until the test sends a byte: its serial monitor may attach late
    while (Serial.available())
        Serial.read();
    delay(500);
    Serial.println("TinyMQ ClientAuth");
    Serial.print("Address: ");
    Serial.println(networkBegin(kWifiSsid, kWifiPass));

    mqtt.setServer(kBroker, 1883);
    mqtt.setClientId("tinymq-auth");
    mqtt.setCredentials(kUser, kPassword);
    if (mqtt.connect()) {
        Serial.println("logged in");
        return;
    }
    switch (mqtt.lastReason()) {
    case tinymq::kBadUserNameOrPassword:
    case tinymq::kNotAuthorized:
        Serial.println("refused: check the user name and password");
        break;
    default:
        Serial.print("not connected, reason 0x");
        Serial.println(mqtt.lastReason(), HEX);
        break;
    }
}

void loop()
{
    mqtt.update();
}
