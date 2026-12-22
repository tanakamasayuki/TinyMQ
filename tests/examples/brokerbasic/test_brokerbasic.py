"""Two clients exchange a message through it, and it prints them coming and going."""

from helpers.example_check import client_of, start


def test_brokerbasic(dut):
    d, _ = start(dut, broker=True)
    a = client_of(client_id="pc-a")
    b = client_of(client_id="pc-b")
    d.expect(r"^in:  pc-b$")
    a.subscribe("room/#", 1)
    b.publish("room/t", "21.5", qos=1)
    m = a.expect()
    assert (m.topic, m.payload) == ("room/t", b"21.5")
    a.close()
    d.expect(r"^out: pc-a$")
    b.close()
