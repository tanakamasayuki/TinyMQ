// Generated from examples/Client/ClientQos/ClientQos.ino by tests/tools/sync_examples.py:
// do not edit. Settings come from tests/.env (build_config.toml).
#ifndef WIFI_SSID
#define WIFI_SSID ""
#define WIFI_PASSWORD ""
#endif
#ifndef HOST_IP
#define HOST_IP ""
#endif
#define PC_IP (sizeof(HOST_IP) > 1 ? HOST_IP : "127.0.0.1")
// en: Quality of service: send with QoS 0, 1 and 2 in turn, and print when the broker confirms.
// ja: QoS。0、1、2 で順に送り、ブローカーから確認が来たら表示する。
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

// en: Called for QoS 1 and 2 only: nothing confirms QoS 0.
// ja: QoS 1 と 2 だけで呼ばれる。QoS 0 には確認がない。
static void onPublished(uint16_t packetId, uint8_t reason, void *)
{
    Serial.print("confirmed ");
    Serial.print(packetId);
    Serial.println(reason < 0x80 ? "" : " (refused)");
}

void setup()
{
    Serial.begin(115200);
    for (uint32_t t = millis(); !Serial.available() && millis() - t < 60000;)
        delay(10);  // until the test sends a byte: its serial monitor may attach late
    while (Serial.available())
        Serial.read();
    delay(500);
    Serial.println("TinyMQ ClientQos");
    Serial.print("Address: ");
    Serial.println(networkBegin(kWifiSsid, kWifiPass));

    mqtt.setServer(kBroker, 1883);
    mqtt.setClientId("tinymq-qos");
    mqtt.setReconnectInterval(5000);  // en: try again every 5 s / ja: つながらなければ 5 秒ごとにやり直す
    mqtt.onPublished(onPublished);
    if (!mqtt.connect()) {
        Serial.print("not connected, reason 0x");
        Serial.println(mqtt.lastReason(), HEX);
    }
}

void loop()
{
    mqtt.update();

    static uint32_t last = 0;
    static uint8_t qos = 0;
    if (mqtt.connected() && millis() - last >= 3000) {
        last = millis();
        // en: 0 for QoS 0, a packet number for QoS 1 / 2, -1 if it could not be sent
        // ja: QoS 0 は 0、QoS 1 / 2 はパケットの番号、送れなければ -1
        int id = mqtt.publish("tinymq/qos", "hello", qos);
        Serial.print("QoS ");
        Serial.print(qos);
        Serial.print(" sent, id ");
        Serial.println(id);
        qos = (qos + 1) % 3;
    }
}
