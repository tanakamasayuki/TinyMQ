"""A value retained before it started is reported as stored, one sent later as new."""

from helpers.example_check import pc_broker, pc_client, start


def test_clientretain(dut, tmp_path):
    with pc_broker(tmp_path) as port:
        pc = pc_client(port)
        pc.publish("tinymq/setting", "from before", qos=1, retain=True)
        d, _ = start(dut)
        d.expect(r"^stored: from before$", 60)
        d.expect(r"^new:    saved at \d+ s$", 20)
        late = pc_client(port, client_id="pc-late")
        late.subscribe("tinymq/setting")
        m = late.expect()
        assert m.retain and m.payload.startswith(b"saved at")
        late.close()
        pc.close()
