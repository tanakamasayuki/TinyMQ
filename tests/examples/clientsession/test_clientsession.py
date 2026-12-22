"""A message published while it is away arrives when it is back."""

from helpers.example_check import pc_broker, pc_client, start


def test_clientsession(dut, tmp_path):
    with pc_broker(tmp_path) as port:
        d, _ = start(dut)
        d.expect(r"^new session$", 30)
        d.expect(r"^away$", 40)
        pc = pc_client(port)
        pc.publish("tinymq/inbox", "while you were out", qos=1)
        d.expect(r"^session resumed$", 20)
        d.expect(r"^tinymq/inbox = while you were out$")
        pc.close()
