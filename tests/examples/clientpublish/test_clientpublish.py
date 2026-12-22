"""The count arrives at the broker, one more each time."""

from helpers.example_check import pc_broker, pc_client, start


def test_clientpublish(dut, tmp_path):
    with pc_broker(tmp_path) as port:
        pc = pc_client(port)
        pc.subscribe("tinymq/count")
        d, _ = start(dut)
        first = int(pc.expect(60).payload)
        assert int(pc.expect(10).payload) == first + 1
        d.expect(r"^sent \d+$")
        pc.close()
