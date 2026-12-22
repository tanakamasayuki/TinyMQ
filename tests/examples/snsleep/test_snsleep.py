"""It says how long it sleeps, then collects what the gateway kept, and connects again."""

import socket
import time

from helpers import sn_peer as snp
from helpers.example_check import start
from helpers.sn_gateway import serve


def test_snsleep(dut):
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as gw:
        gw.bind(("0.0.0.0", 1884))
        d, _ = start(dut)
        seen = []
        serve(gw, seen, time.time() + 90, lambda s: [t for t, _ in s].count(snp.CONNECT) == 2)
        types = [t for t, _ in seen]
        sleep = dict(seen)[snp.DISCONNECT]
        assert int.from_bytes(sleep, "big") == 30
        assert types.index(snp.DISCONNECT) < types.index(snp.PINGREQ)
        d.expect(r"^asleep$")
        d.expect(r"^checking$")
        d.expect(r"^cmd/x = kept$")
        # the first connection starts clean, the next one goes on with it
        connects = [snp.flags(clean=True) & b[0] for t, b in seen if t == snp.CONNECT]
        assert connects[0] and not connects[1]
