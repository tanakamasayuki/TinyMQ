"""Two clients exchange a message through it."""

from helpers.example_check import client_of, start


def test_brokertcpserver(dut):
    start(dut, broker=True)
    a = client_of(client_id="pc-a")
    b = client_of(client_id="pc-b")
    a.subscribe("room/#", 1)
    b.publish("room/t", "21.5", qos=1)
    assert a.expect().payload == b"21.5"
    a.close()
    b.close()
