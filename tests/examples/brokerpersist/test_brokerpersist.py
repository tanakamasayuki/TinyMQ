"""A retained message is saved. On an ESP32 it is there again after a reset."""

import time

from helpers.example_check import client_of, is_esp32, reset_esp32, start, started


def test_brokerpersist(dut):
    d, _ = start(dut, broker=True)
    # the first boot formats the flash, which takes a while
    d.expect(r"^(state loaded|no saved state)$", 240)
    value = f"kept-{int(time.time())}"
    pc = client_of()
    pc.publish("persist/x", value, qos=1, retain=True)
    pc.close()
    d.expect(r"^state saved$", 10)
    if not is_esp32(dut):
        return
    reset_esp32(d)
    started(d, r"Broker at \S+")
    d.expect(r"^state loaded$", 30)
    pc = client_of()
    pc.subscribe("persist/x", 1)
    m = pc.expect(10)
    assert m.retain and m.payload == value.encode(), (m.topic, m.payload)
    pc.publish("persist/x", "", qos=1, retain=True)  # leave nothing behind
    pc.close()
    d.expect(r"^state saved$", 10)
