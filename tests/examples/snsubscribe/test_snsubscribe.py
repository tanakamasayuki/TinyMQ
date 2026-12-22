"""It connects, subscribes, publishes with QoS 1 and prints what it is sent."""

import socket
import time

from helpers import sn_peer as snp
from helpers.example_check import start
from helpers.sn_gateway import serve


def test_snsubscribe(dut):
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as gw:
        gw.bind(("0.0.0.0", 1884))
        d, _ = start(dut)
        seen = []
        peer = serve(gw, seen, time.time() + 60, lambda s: s and s[-1][0] == snp.PUBLISH)
        d.expect(r"^connected$")
        bodies = {t: body for t, body in seen}
        assert bodies[snp.CONNECT][4:] == b"tinymq-sn"
        assert bodies[snp.SUBSCRIBE][3:] == b"cmd/#"
        assert bodies[snp.REGISTER][4:] == b"sensors/uptime"
        int(bodies[snp.PUBLISH][5:])
        gw.sendto(snp.frame(snp.REGISTER, b"\x03\x03\x00\x09cmd/led"), peer)
        gw.sendto(snp.frame(snp.PUBLISH, bytes([snp.flags(qos=0)]) + b"\x03\x03\x00\x00on"), peer)
        d.expect(r"^cmd/led = on$")
