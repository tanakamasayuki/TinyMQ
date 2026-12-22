// en: Survive a restart: keep retained messages and persistent sessions in flash (LittleFS).
// ja: 再起動しても忘れない。retain と永続セッションを Flash(LittleFS)に残す。
#include "BoardNetwork.h"
#include <LittleFS.h>
#include <TinyMQ.h>

// en: Your Wi-Fi (not used on Ethernet boards).
// ja: 自分の Wi-Fi(Ethernet のボードでは使わない)。
static const char *kWifiSsid = "your-ssid";
static const char *kWifiPass = "your-passphrase";

static const char *kStateFile = "/tinymq.state";
static const char *kNewFile = "/tinymq.new";

TinyMQBroker broker;
TinyMQLwipListener tcp(1883);

// en: The broker reads and writes its state through these two. Any storage will do.
// ja: ブローカーは、この 2 つを通して状態を読み書きする。保存先は何でもよい。
struct FileSink : tinymq::StateSink {
    File f;
    bool write(const uint8_t *data, size_t len) override { return f.write(data, len) == len; }
};
struct FileSource : tinymq::StateSource {
    File f;
    bool read(uint8_t *data, size_t len) override { return (size_t)f.read(data, len) == len; }
};

static bool changed = false;
static uint32_t changedAt = 0;

static void onRetainedChange(tinymq::Bytes, bool, void *)
{
    if (!changed)
        changedAt = millis();
    changed = true;
}

static void save()
{
    // en: Write a new file, then swap: a reset in the middle leaves a good file.
    // ja: 新しいファイルに書いてから入れ替える。途中でリセットされても、正しいファイルが残る。
    FileSink sink;
    sink.f = LittleFS.open(kNewFile, "w");
    bool ok = sink.f && broker.saveState(sink);
    sink.f.close();
    if (ok) {
        LittleFS.remove(kStateFile);
        ok = LittleFS.rename(kNewFile, kStateFile);
    }
    Serial.println(ok ? "state saved" : "state not saved");
}

static void load()
{
    FileSource source;
    source.f = LittleFS.open(LittleFS.exists(kStateFile) ? kStateFile : kNewFile, "r");
    if (!source.f) {
        Serial.println("no saved state");
        return;
    }
    Serial.println(broker.loadState(source) ? "state loaded" : "state unreadable");
    source.f.close();
}

void setup()
{
    Serial.begin(115200);
    delay(500);
    Serial.println("TinyMQ BrokerPersist");
    Serial.print("Broker at ");
    Serial.println(networkBegin(kWifiSsid, kWifiPass));
#ifdef ARDUINO_ARCH_ESP32
    LittleFS.begin(true);  // en: true: format on first use / ja: true: 初回にフォーマットする
#else
    LittleFS.begin();
#endif

    broker.begin();
    load();  // en: before clients connect / ja: クライアントがつながる前に
    broker.onRetainedChange(onRetainedChange);
    tcp.begin();
    broker.addListener(tcp);
}

void loop()
{
    broker.update();
    // en: Flash wears out, so gather changes for 2 s before writing.
    // ja: Flash は書くたびに傷むので、変化を 2 秒ためてから書く。
    if (changed && millis() - changedAt >= 2000) {
        changed = false;
        save();
    }
}
