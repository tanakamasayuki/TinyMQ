// en: A broker: this board passes messages between the clients that connect to it.
// ja: ブローカー。つないできたクライアントの間で、このボードがメッセージを仲立ちする。
#include "BoardNetwork.h"
#include <TinyMQ.h>

// en: Your Wi-Fi (not used on Ethernet boards).
// ja: 自分の Wi-Fi(Ethernet のボードでは使わない)。
static const char *kWifiSsid = "your-ssid";
static const char *kWifiPass = "your-passphrase";

TinyMQBroker broker;           // en: the broker itself / ja: ブローカー本体
TinyMQLwipListener tcp(1883);  // en: where clients come in / ja: クライアントの受け口

static void onClient(tinymq::Bytes id, bool connected, void *)
{
    Serial.print(connected ? "in:  " : "out: ");
    Serial.write(id.data, id.len);
    Serial.println();
}

void setup()
{
    Serial.begin(115200);
    delay(500);
    Serial.println("TinyMQ BrokerBasic");
    Serial.print("Broker at ");
    Serial.println(networkBegin(kWifiSsid, kWifiPass));

    broker.begin();
    tcp.begin();
    broker.addListener(tcp);
    broker.onClient(onClient);
}

void loop()
{
    broker.update();  // en: everything happens here / ja: 仕事はすべてこの中でする
}
