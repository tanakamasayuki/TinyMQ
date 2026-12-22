// en: Joins the network. The same file is in every example; nothing here is about MQTT.
//     Boards with Ethernet (ESP32-P4, CH32V) use the cable and ignore the Wi-Fi settings.
// ja: ネットワークにつなぐ。どのサンプルにも同じファイルが入っていて、MQTT の話は出てこない。
//     Ethernet のボード(ESP32-P4、CH32V)はケーブルを使い、Wi-Fi の設定は無視する。
#pragma once

#include <Arduino.h>

#if defined(ARDUINO_ARCH_CH32RV)
#include <Network.h>
#define BOARD_ETHERNET 1
#elif defined(CONFIG_IDF_TARGET_ESP32P4)
#include <ETH.h>
#define BOARD_ETHERNET 1
#else
#include <WiFi.h>
#include <WiFiUdp.h>
#if !defined(ARDUINO_ARCH_ESP32)
// en: Cores whose TCP and UDP classes only have the older names.
// ja: TCP と UDP のクラスに、古い方の名前しかないコア。
using NetworkClient = WiFiClient;
using NetworkUDP = WiFiUDP;
#endif
#endif

// en: Waits until the board has an address, and returns it.
// ja: アドレスが付くまで待ち、そのアドレスを返す。
static IPAddress networkBegin(const char *ssid, const char *pass)
{
#ifdef BOARD_ETHERNET
    (void)ssid;
    (void)pass;
    ETH.begin();
    while (!ETH.hasIP())
        delay(100);
    return ETH.localIP();
#else
    WiFi.mode(WIFI_STA);
#ifdef ARDUINO_ARCH_ESP32
    WiFi.setSleep(false);  // en: power save delays what arrives / ja: 省電力は受信を遅らせる
#endif
    WiFi.begin(ssid, pass);
    while (WiFi.status() != WL_CONNECTED)
        delay(200);
    return WiFi.localIP();
#endif
}
