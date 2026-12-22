"""The sketch gets "sensors/#" and publishes "board/uptime"."""

from helpers.example_check import client_of, start


def test_brokerlocal(dut):
    d, _ = start(dut, broker=True)
    pc = client_of()
    pc.publish("sensors/room", "22.5", qos=1)
    d.expect(r"^sensors/room = 22\.5$")
    pc.subscribe("board/uptime")
    int(pc.expect(10).payload)
    pc.close()
