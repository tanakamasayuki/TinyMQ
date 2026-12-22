#!/usr/bin/env python3
"""What each feature costs: builds one small sketch per feature and prints
flash and static RAM next to the same sketch without TinyMQ.

    python3 tests/tools/size_report.py                  # ESP32, every feature
    python3 tests/tools/size_report.py -p ch32v307 client_qos0 broker
    python3 tests/tools/size_report.py --symbols broker # and TinyMQ's functions in the image, largest first

A feature a sketch does not use should not show up in its row: the point of
this report is to notice when it does. Nothing is written to a board.
"""

import argparse
import json
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]

PROFILES = {
    "esp32": ("esp32:esp32:esp32", "esp32:esp32 (3.3.13)",
              "https://espressif.github.io/arduino-esp32/package_esp32_index.json"),
    "ch32v307": ("ch32-riscv-ug:ch32rv:CH32V307:part=CH32V307VCT6,ramsplit=192k_128k", "ch32-riscv-ug:ch32rv (0.36.0)",
                 "https://ch32-riscv-ug.github.io/ArduinoCore-CH32RV/package_ch32-riscv-ug_index.json"),
}

NET = {
    "esp32": '#include <WiFi.h>\nstatic void net() { WiFi.begin("ssid", "pass"); while (!WiFi.isConnected()) delay(10); }\n',
    "ch32v307": "#include <Network.h>\nstatic void net() { ETH.begin(); while (!ETH.hasIP()) delay(10); }\n",
}

INCLUDE = "#include <TinyMQ.h>\n"
MSG = "static void onMessage(const tinymq::Message &m, void *) { Serial.write(m.payload, m.payloadLen); }\n"
CLIENT = "NetworkClient tcp; TinyMQClient mqtt(tcp);\n" + MSG
CONNECT = 'mqtt.setServer(IPAddress(192, 168, 1, 10), 1883); mqtt.setClientId("a"); mqtt.connect();'
BROKER = "TinyMQBroker broker; TinyMQLwipListener tcp(1883);\n" + MSG
BEGIN = "broker.begin(); tcp.begin(); broker.addListener(tcp);"
SN = "NetworkUDP udp; TinyMQClientSn sn(udp);\n"
SN_BEGIN = "udp.begin(0); sn.setGateway(IPAddress(192, 168, 1, 20), 1884);"
SINK = """struct Out : tinymq::StateSink { bool write(const uint8_t *d, size_t n) override { return Serial.write(d, n) == n; } } out;
struct In : tinymq::StateSource { bool read(uint8_t *d, size_t n) override { return Serial.readBytes((char *)d, n) == n; } } in;
"""

# name: (the row it is compared with, globals, setup, loop)
FEATURES = {
    "base_tcp": (None, "NetworkClient tcp;\n",
                 "tcp.connect(IPAddress(192, 168, 1, 10), 1883);",
                 'if (tcp.available()) Serial.write(tcp.read()); tcp.write((const uint8_t *)"x", 1); if (!tcp.connected()) tcp.stop();'),
    "base_udp": (None, "NetworkUDP udp;\n", "udp.begin(0);",
                 'udp.beginPacket(IPAddress(192, 168, 1, 20), 1884); udp.write((const uint8_t *)"x", 1); udp.endPacket(); if (udp.parsePacket()) Serial.write(udp.read());'),
    "base_net": (None, "", "", "Serial.println(millis());"),
    "client_qos0": ("base_tcp", CLIENT, CONNECT, 'mqtt.update(); mqtt.publish("t", "x");'),
    "client_subscribe": ("base_tcp", CLIENT, "mqtt.onMessage(onMessage); " + CONNECT + ' mqtt.subscribe("c");', "mqtt.update();"),
    "client_mqtt5": ("base_tcp", CLIENT, "mqtt.setProtocolVersion(tinymq::kMqtt5); mqtt.onMessage(onMessage); " + CONNECT + ' mqtt.subscribe("c");', "mqtt.update();"),
    "client_auth5": ("base_tcp", CLIENT + "static bool onAuth(uint8_t, tinymq::Bytes, tinymq::Bytes, uint8_t *, size_t, size_t &, void *) { return true; }\n",
                     "mqtt.setProtocolVersion(tinymq::kMqtt5); mqtt.onAuth(onAuth); mqtt.onMessage(onMessage); " + CONNECT + ' mqtt.subscribe("c");', "mqtt.update();"),
    "broker": ("base_net", BROKER, BEGIN, "broker.update();"),
    "broker_local": ("base_net", BROKER, BEGIN + ' broker.onMessage(onMessage); broker.subscribe("#");', 'broker.update(); broker.publish("t", "x");'),
    "broker_sys": ("base_net", BROKER, BEGIN + " broker.setSysInterval(10);", "broker.update();"),
    "broker_auth5": ("base_net", BROKER + "static uint8_t onAuth(tinymq::AuthStep &, void *) { return 0; }\n", BEGIN + " broker.onEnhancedAuth(onAuth);", "broker.update();"),
    "broker_persist": ("base_net", BROKER + SINK, BEGIN + " broker.loadState(in);", "broker.update(); broker.saveState(out);"),
    "broker_sn": ("base_udp", BROKER + "NetworkUDP udp; TinyMQSnListener sn(udp);\n", BEGIN + " udp.begin(1884); broker.addListener(sn);", "broker.update();"),
    "broker_bridge": ("base_tcp", BROKER + "NetworkClient up; TinyMQBridge bridge(up);\n",
                      BEGIN + ' bridge.client().setServer(IPAddress(192, 168, 1, 10), 1883); bridge.addTopic("a/#", TinyMQBridge::kOut); broker.addListener(bridge);', "broker.update();"),
    "sn_qos_minus_one": ("base_udp", SN, SN_BEGIN, 'sn.publishPredefined(1, "x");'),
    "sn_subscribe": ("base_udp", SN, SN_BEGIN + ' sn.connect("a"); sn.subscribe("c", 1);', 'sn.update(); sn.publish("t", "x", 1);'),
}


def build(name, profile, work, defines, lib):
    _, globals_, setup, loop = FEATURES[name]
    d = work / f"{name}_{profile}"
    d.mkdir(parents=True, exist_ok=True)
    (d / f"{d.name}.ino").write_text(
        # every include first: the prototypes Arduino generates go before the first function
        f"{INCLUDE if 'TinyMQ' in globals_ else ''}{NET[profile]}{globals_}void setup() {{ Serial.begin(115200); net(); {setup} }}\nvoid loop() {{ {loop} delay(1); }}\n")
    fqbn, platform, index = PROFILES[profile]
    (d / "sketch.yaml").write_text(
        f"profiles:\n  p:\n    fqbn: {fqbn}\n    platforms:\n      - platform: {platform}\n"
        f"        platform_index_url: {index}\n    libraries:\n      - dir: {lib}\ndefault_profile: p\n")
    cmd = ["arduino-cli", "compile", "--json", "--profile", "p", "--build-path", str(d / "build")]
    if defines:
        cmd += ["--build-property", "compiler.cpp.extra_flags=" + " ".join("-D" + x for x in defines)]
    r = subprocess.run(cmd + [str(d)], capture_output=True, text=True)
    out = json.loads(r.stdout or "{}")
    res = out.get("builder_result") or {}
    sizes = {s["name"]: s["size"] for s in res.get("executable_sections_size") or []}
    if not out.get("success") or "text" not in sizes:
        return None, (out.get("compiler_err") or r.stderr or r.stdout)[-2500:]
    return (sizes["text"], sizes.get("data", 0)), d / "build" / f"{d.name}.ino.elf"


def symbols(elf):
    nm = sorted(Path.home().glob(".arduino15/internal/esp32_esp-x32_*/**/bin/xtensa-esp32-elf-nm"))
    nm = str(nm[-1]) if nm and "ch32" not in str(elf) else "nm"
    text = subprocess.run([nm, "-CS", "--size-sort", "-r", str(elf)], capture_output=True, text=True).stdout
    for line in text.splitlines():
        m = re.match(r"\S+ (\S+) (\S) (.*(?:tinymq|TinyMQ).*|broker|mqtt|sn|tcp|bridge)$", line)
        if m:
            print(f"    {int(m[1], 16):6} {m[2]} {m[3][:110]}")


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("features", nargs="*", help="default: all of them")
    ap.add_argument("-p", "--profile", choices=PROFILES, default="esp32")
    ap.add_argument("-D", dest="defines", action="append", default=[], help="a TINYMQ_... setting, NAME=VALUE")
    ap.add_argument("--symbols", action="store_true", help="list TinyMQ's symbols in each image")
    ap.add_argument("--lib", type=Path, default=ROOT, help="the TinyMQ to measure (default: this one)")
    ap.add_argument("--work", type=Path, help="keep the builds here (default: a temporary directory)")
    a = ap.parse_args()
    for f in a.features:
        if f not in FEATURES:
            ap.error(f"unknown feature {f} (one of {', '.join(FEATURES)})")
    names = a.features or [f for f in FEATURES if FEATURES[f][0]]
    tmp = None if a.work else tempfile.TemporaryDirectory()
    work = a.work or Path(tmp.name)
    base, failed = {}, 0
    print(f"{a.profile} ({PROFILES[a.profile][1]}) {' '.join(a.defines)}\n{'':20}{'flash':>9}{'RAM':>9}", flush=True)
    for f in names:
        b = FEATURES[f][0]
        if b and b not in base:
            base[b] = build(b, a.profile, work, a.defines, a.lib)[0]
        size, info = build(f, a.profile, work, a.defines, a.lib)
        if not size:
            failed = 1
            print(f"{f:20}  build failed\n{info}", flush=True)
            continue
        ref = base.get(b) or (0, 0)
        print(f"{f:20}{size[0] - ref[0]:+9}{size[1] - ref[1]:+9}", flush=True)
        if a.symbols:
            symbols(info)
    return failed


if __name__ == "__main__":
    sys.exit(main())
