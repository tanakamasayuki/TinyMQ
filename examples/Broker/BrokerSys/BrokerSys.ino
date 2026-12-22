// en: How the broker is doing: numbers on the serial port, and on "$SYS/broker/..." for any client.
// ja: ブローカーの様子を見る。シリアルに数を出し、"$SYS/broker/..." でクライアントにも知らせる。
#include "BoardNetwork.h"
#include <TinyMQ.h>

// en: Your Wi-Fi (not used on Ethernet boards).
// ja: 自分の Wi-Fi(Ethernet のボードでは使わない)。
static const char *kWifiSsid = "your-ssid";
static const char *kWifiPass = "your-passphrase";

TinyMQBroker broker;
TinyMQLwipListener tcp(1883);

void setup()
{
    Serial.begin(115200);
    delay(500);
    Serial.println("TinyMQ BrokerSys");
    Serial.print("Broker at ");
    Serial.println(networkBegin(kWifiSsid, kWifiPass));

    broker.begin();
    tcp.begin();
    broker.addListener(tcp);
    broker.setSysInterval(10);  // en: publish $SYS every 10 s (default: never) / ja: 10 秒ごとに $SYS を出す(既定は出さない)
}

void loop()
{
    broker.update();

    static uint32_t last = 0;
    if (millis() - last >= 10000) {
        last = millis();
        Serial.print("clients ");
        Serial.print(broker.clients());
        Serial.print(", subscriptions ");
        Serial.print(broker.subscriptions());
        Serial.print(", retained ");
        Serial.print(broker.retained());
        Serial.print(", pool ");
        Serial.print(broker.poolUsed());
        Serial.print("/");
        Serial.print(broker.poolCapacity());
        // en: messages lost because a queue or the pool was full
        // ja: キューやプールが一杯で捨てたメッセージ
        Serial.print(", dropped ");
        Serial.println(broker.droppedMessages());
    }
}
