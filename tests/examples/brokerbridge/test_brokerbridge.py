"""Topics go up and down between it and mosquitto on the PC, with the prefix."""

import pytest

from helpers.example_check import client_of, pc_broker, pc_client, start


def test_brokerbridge(dut, tmp_path):
    if str(dut.serial.proc.port).startswith("socket"):
        pytest.skip("on the host core both brokers would need port 1883 of this PC")
    with pc_broker(tmp_path) as port:
        d, _ = start(dut, broker=True)
        d.expect(r"^upstream up$", 40)
        up = pc_client(port, client_id="pc-upstream")
        local = client_of(client_id="pc-local")
        up.subscribe("site1/sensors/#", 1)
        local.subscribe("cmd/#", 1)
        local.publish("sensors/t", "21", qos=1)
        m = up.expect(10)
        assert (m.topic, m.payload) == ("site1/sensors/t", b"21")
        up.publish("site1/cmd/led", "on", qos=1)
        m = local.expect(10)
        assert (m.topic, m.payload) == ("cmd/led", b"on")
        local.close()
        up.close()
