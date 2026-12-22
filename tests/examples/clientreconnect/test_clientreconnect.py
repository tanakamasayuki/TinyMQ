"""It connects, notices the broker going away, and connects again."""

from helpers.example_check import pc_broker, start


def test_clientreconnect(dut, tmp_path):
    with pc_broker(tmp_path / "1"):
        d, _ = start(dut)
        d.expect(r"^connected$", 30)
    d.expect(r"^disconnected, reason 0x", 40)
    with pc_broker(tmp_path / "2"):
        d.expect(r"^connected$", 40)
