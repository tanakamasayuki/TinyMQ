"""It prints its numbers and publishes them below "$SYS/broker/"."""

from helpers.example_check import client_of, start


def test_brokersys(dut):
    d, _ = start(dut, broker=True)
    pc = client_of()
    pc.subscribe("$SYS/broker/clients/connected")
    # the first one is the retained value from before this connection
    assert any(int(pc.expect(15).payload) >= 1 for _ in range(3))
    d.expect(r"^clients 1, subscriptions 1, retained \d+, pool \d+/\d+, dropped 0$", 25)
    pc.close()
