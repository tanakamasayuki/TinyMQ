// en: Sleep: the gateway keeps messages while the device is quiet, and hands them over when asked.
// ja: スリープ。機器が黙っている間、ゲートウェイがメッセージを預かり、聞かれたら渡す。
#include "BoardNetwork.h"
#include <TinyMQ.h>

// en: Your Wi-Fi (not used on Ethernet boards).
// ja: 自分の Wi-Fi(Ethernet のボードでは使わない)。
static const char *kWifiSsid = "your-ssid";
static const char *kWifiPass = "your-passphrase";

// en: The MQTT-SN gateway: a board running BrokerSn.
// ja: MQTT-SN のゲートウェイ。BrokerSn を動かすボード。
static const IPAddress kGateway(192, 168, 1, 20);

NetworkUDP udp;
TinyMQClientSn sn(udp);

static void onMessage(const tinymq::SnMessage &m, void *)
{
    Serial.print(m.topic ? m.topic : "?");
    Serial.print(" = ");
    Serial.write(m.payload, m.payloadLen);
    Serial.println();
}

// en: `clean`: start a new session; otherwise go on with the subscription we had.
// ja: clean: 新しいセッションで始める。そうでなければ、前の購読のまま続ける。
static bool connect(bool clean)
{
    sn.setCleanSession(clean);
    if (!sn.connect())
        return false;
    return !clean || sn.subscribe("cmd/#", 1) >= 0;
}

void setup()
{
    Serial.begin(115200);
    delay(500);
    Serial.println("TinyMQ SnSleep");
    Serial.print("Address: ");
    Serial.println(networkBegin(kWifiSsid, kWifiPass));

    udp.begin(0);
    sn.setGateway(kGateway, 1884);
    sn.setClientId("tinymq-sleep");
    sn.setRetry(2000, 3);
    sn.onMessage(onMessage);
    Serial.println(connect(true) ? "connected" : "no gateway");
}

void loop()
{
    static bool fresh = false;
    if (!sn.connected()) {
        // en: After a failure the gateway may have forgotten us, so start over.
        // ja: 失敗した後は、ゲートウェイに忘れられているかもしれないので、最初からやり直す。
        fresh = !connect(fresh);
        if (fresh) {
            delay(5000);
            return;
        }
    }
    sn.publish("sensors/awake", "1", 1);

    // en: "Keep my messages; I will ask within 30 s."
    // ja: 「メッセージを預かって。30 秒以内に聞きに来るから」
    sn.sleep(30);
    Serial.println("asleep");

    // en: Turn the radio off or use the chip's light sleep here.
    // ja: ここで無線を切ったり、チップのライトスリープを使ったりする。
    delay(10000);

    Serial.println("checking");
    sn.checkMessages();  // en: onMessage() runs for each / ja: 1 つごとに onMessage() が呼ばれる
}
