"""It announces "online"; when its connection is cut, the broker says "offline"."""

from helpers.example_check import pc_broker, pc_client, start


def test_clientwill(dut, tmp_path):
    with pc_broker(tmp_path) as port:
        pc = pc_client(port)
        pc.subscribe("tinymq/status", 1)
        d, _ = start(dut)
        assert pc.expect(60).payload == b"online"
        # a second client with its name: the broker cuts the first one off
        thief = pc_client(port, client_id="tinymq-will")
        assert pc.expect(10).payload == b"offline"
        thief.close()
        assert pc.expect(20).payload == b"online"
        pc.close()
