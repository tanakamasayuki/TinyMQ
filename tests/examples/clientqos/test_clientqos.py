"""QoS 0 gets no confirmation, QoS 1 and 2 are confirmed by their packet number."""

from helpers.example_check import pc_broker, pc_client, start


def test_clientqos(dut, tmp_path):
    with pc_broker(tmp_path) as port:
        pc = pc_client(port)
        pc.subscribe("tinymq/qos", 2)
        d, _ = start(dut)
        d.expect(r"^QoS 0 sent, id 0$", 60)
        for qos in (1, 2):
            packet = d.expect(rf"^QoS {qos} sent, id ([1-9]\d*)$").group(1)
            d.expect(rf"^confirmed {packet}$")
        assert [pc.expect(10).qos for _ in range(3)] == [0, 1, 2]
        pc.close()
