"""Two datagrams every 5 s, without a connection."""

import socket

from helpers import sn_peer as snp
from helpers.example_check import start


def test_snpublish(dut):
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as gw:
        gw.bind(("0.0.0.0", 1884))
        gw.settimeout(20)
        start(dut)
        got = {}
        while len(got) < 2:
            data = gw.recv(1024)
            assert data[1] == snp.PUBLISH
            f = snp.parse_flags(data[2])
            assert f["qos"] == -1
            got[f["topic_type"], int.from_bytes(data[3:5], "big")] = data[7:]
        assert got[snp.PREDEFINED, 1] == b"21.5"
        int(got[snp.SHORT, snp.short_id("up")])
