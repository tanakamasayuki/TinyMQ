#!/usr/bin/env python3
"""Keeps what is generated from the examples in step with them.

In examples/: every example gets the same BoardNetwork.h (ClientPublish's is
the original) and a sketch.yaml with the boards it runs on.

In tests/examples/<name>/: a copy of the example to run. It is verbatim
except its settings, which become macros fed from tests/.env through
build_config.toml:

    the Wi-Fi             ->  WIFI_SSID / WIFI_PASSWORD  (TEST_WIFI_SSID / TEST_WIFI_PASSWORD)
    the broker or gateway ->  HOST_IP                    (TEST_HOST_IP: the PC; 127.0.0.1 without it)

The copies also run on the host core. It has no lwIP, so there the
brokers listen through WiFiServer. A copy starts when the test sends it a
byte, so that its first lines are not lost.

    python3 tests/tools/sync_examples.py           # write
    python3 tests/tools/sync_examples.py --check   # exit 1 if something is out of date

The tests run --check first, so an example and its test cannot drift apart.
"""

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
EXAMPLES = ROOT / "examples"
COPIES = ROOT / "tests" / "examples"
NETWORK = EXAMPLES / "Client" / "ClientPublish" / "BoardNetwork.h"

ESP32 = ("esp32:esp32 (3.3.13)", "https://espressif.github.io/arduino-esp32/package_esp32_index.json")
PICO = ("rp2040:rp2040 (6.4.0)", "https://github.com/earlephilhower/arduino-pico/releases/download/global/package_rp2040_index.json")
CH32 = ("ch32-riscv-ug:ch32rv (0.37.0)", "https://ch32-riscv-ug.github.io/ArduinoCore-CH32RV/package_ch32-riscv-ug_index.json")
HOST = ("lang-ship:host (1.7.1)", "https://tanakamasayuki.github.io/lang-ship-arduino-core/package_lang-ship_index.json")
BOARDS = {
    "host": ("lang-ship:host:host", HOST),
    "esp32": ("esp32:esp32:esp32", ESP32),
    "esp32s3": ("esp32:esp32:esp32s3", ESP32),
    "esp32p4": ("esp32:esp32:esp32p4", ESP32),
    "picow": ("rp2040:rp2040:rpipicow", PICO),
    "ch32v307": ("ch32-riscv-ug:ch32rv:CH32V307:part=CH32V307VCT6,ramsplit=192k_128k", CH32),
    "ch32v203rb": ("ch32-riscv-ug:ch32rv:CH32V203:part=CH32V203RBT6,clock=120", CH32),
}

ALL = ["esp32", "esp32s3", "esp32p4", "picow", "ch32v307", "ch32v203rb"]
BROKER = ["esp32", "esp32s3", "esp32p4", "picow", "ch32v307"]
WIFI_AND_P4 = ["esp32", "esp32s3", "esp32p4", "picow"]
WIFI = ["esp32", "esp32s3", "picow"]

# example -> (boards, whether its copy runs in the tests)
TABLE = {
    "Client/ClientPublish": (ALL, True),
    "Client/ClientSubscribe": (ALL, True),
    "Client/ClientReconnect": (ALL, True),
    "Client/ClientQos": (ALL, True),
    "Client/ClientRetain": (ALL, True),
    "Client/ClientWill": (ALL, True),
    "Client/ClientSession": (ALL, True),
    "Client/ClientAuth": (ALL, True),
    "Client/ClientTls": (WIFI, False),  # needs a certificate
    "Client/ClientMqtt5": (ALL, True),
    "Broker/BrokerBasic": (BROKER, True),
    "Broker/BrokerLocal": (BROKER, True),
    "Broker/BrokerAuth": (BROKER, True),
    "Broker/BrokerSys": (BROKER, True),
    "Broker/BrokerBridge": (BROKER, True),
    "Broker/BrokerPersist": (WIFI_AND_P4, True),  # LittleFS
    "Broker/BrokerSn": (BROKER, True),
    "Broker/BrokerTcpServer": (WIFI, True),
    "MqttSn/SnPublish": (ALL, True),
    "MqttSn/SnSubscribe": (ALL, True),
    "MqttSn/SnSleep": (ALL, True),
}

SETTINGS = [
    ('static const char *kWifiSsid = "your-ssid";', "static const char *kWifiSsid = WIFI_SSID;"),
    ('static const char *kWifiPass = "your-passphrase";', "static const char *kWifiPass = WIFI_PASSWORD;"),
    ('static const char *kBroker = "192.168.1.10";', "static const char *kBroker = PC_IP;"),
    ('static const char *kUpstream = "broker.example.com";', "static const char *kUpstream = PC_IP;"),
    ("static const IPAddress kGateway(192, 168, 1, 20);", "static const IPAddress kGateway = [] { IPAddress a; a.fromString(PC_IP); return a; }();"),
]
LISTENER = "TinyMQLwipListener tcp(1883);"
SERIAL = "    Serial.begin(115200);\n"
WAIT = """    for (uint32_t t = millis(); !Serial.available() && millis() - t < 60000;)
        delay(10);  // until the test sends a byte: its serial monitor may attach late
    while (Serial.available())
        Serial.read();
"""
HOST_LISTENER = """#ifdef TINYMQ_HAS_LWIP
TinyMQLwipListener tcp(1883);
#else
WiFiServer tcpServer(1883);
struct HostListener : TinyMQTcpListener<WiFiServer> {
    HostListener() : TinyMQTcpListener<WiFiServer>(tcpServer) {}
    void begin() { tcpServer.begin(); }
} tcp;
#endif"""
HEADER = """// Generated from examples/{path}/{name}.ino by tests/tools/sync_examples.py:
// do not edit. Settings come from tests/.env (build_config.toml).
#ifndef WIFI_SSID
#define WIFI_SSID ""
#define WIFI_PASSWORD ""
#endif
#ifndef HOST_IP
#define HOST_IP ""
#endif
#define PC_IP (sizeof(HOST_IP) > 1 ? HOST_IP : "127.0.0.1")
"""
BUILD_CONFIG = """[defines]
TEST_WIFI_SSID = "WIFI_SSID"
TEST_WIFI_PASSWORD = "WIFI_PASSWORD"
TEST_HOST_IP = "HOST_IP"
"""


def sketch_yaml(boards):
    text = "profiles:\n"
    for b in boards:
        fqbn, (platform, index) = BOARDS[b]
        port = "    port: socket://localhost\n" if b == "host" else ""
        text += (f"  {b}:\n    fqbn: {fqbn}\n{port}    platforms:\n      - platform: {platform}\n"
                 f"        platform_index_url: {index}\n    libraries:\n      - dir: ../../../\n\n")
    return text + f"default_profile: {boards[0]}\n"


def expected_files():
    found = {str(p.parent.relative_to(EXAMPLES)) for p in EXAMPLES.rglob("*.ino")}
    if found != set(TABLE):
        raise SystemExit(f"TABLE and examples/ differ: {sorted(found ^ set(TABLE))}")
    network = NETWORK.read_text()
    out = {}
    for path, (boards, tested) in TABLE.items():
        src = EXAMPLES / path
        out[src / "BoardNetwork.h"] = network
        out[src / "sketch.yaml"] = sketch_yaml(boards)
        if not tested:
            continue
        text = (src / f"{src.name}.ino").read_text()
        for old, new in SETTINGS:
            text = text.replace(old, new)
        if "your-ssid" in text or "192, 168" in text or '"192.168' in text or "example.com" in text:
            raise SystemExit(f"examples/{path}: a setting this script does not know")
        text = text.replace(LISTENER, HOST_LISTENER)
        if text.count(SERIAL) != 1:
            raise SystemExit(f"examples/{path}: Serial.begin(115200); is not there once")
        text = text.replace(SERIAL, SERIAL + WAIT)
        d = COPIES / src.name.lower()
        out[d / f"{d.name}.ino"] = HEADER.format(path=path, name=src.name) + text
        out[d / "BoardNetwork.h"] = network
        out[d / "sketch.yaml"] = sketch_yaml(["host"] + boards)
        out[d / "build_config.toml"] = BUILD_CONFIG
    return out


def main():
    stale = [(p, t) for p, t in expected_files().items() if not p.exists() or p.read_text() != t]
    if "--check" in sys.argv[1:]:
        if stale:
            print("out of date (run tests/tools/sync_examples.py):", *(p.relative_to(ROOT) for p, _ in stale), sep="\n  ")
        return 1 if stale else 0
    for path, text in stale:
        path.parent.mkdir(parents=True, exist_ok=True)
        path.write_text(text)
        print(f"wrote {path.relative_to(ROOT)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
