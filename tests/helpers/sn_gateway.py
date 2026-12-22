"""A scripted MQTT-SN gateway on the PC, just enough for the examples."""

import time

from helpers import sn_peer as snp


def serve(gw, seen, deadline, until):
    """Answers as an MQTT-SN gateway until `until(seen)`; returns the peer.
    `seen` collects (message type, body)."""
    peer = None
    while not until(seen):
        gw.settimeout(max(0.1, deadline - time.time()))
        data, peer = gw.recvfrom(1024)
        t, body = data[1], data[2:]
        seen.append((t, body))
        if t == snp.CONNECT:
            gw.sendto(snp.frame(snp.CONNACK, b"\x00"), peer)
        elif t == snp.SUBSCRIBE:
            gw.sendto(snp.frame(snp.SUBACK, bytes([body[0] & 0x60, 0, 0]) + body[1:3] + b"\x00"), peer)
        elif t == snp.REGISTER:
            gw.sendto(snp.frame(snp.REGACK, b"\x02\x02" + body[2:4] + b"\x00"), peer)
        elif t == snp.PUBLISH and snp.parse_flags(body[0])["qos"] == 1:
            gw.sendto(snp.frame(snp.PUBACK, body[1:5] + b"\x00"), peer)
        elif t == snp.DISCONNECT:
            gw.sendto(snp.frame(snp.DISCONNECT), peer)
        elif t == snp.PINGREQ:
            if body:  # awake for a moment: hand over what was kept
                gw.sendto(snp.frame(snp.REGISTER, b"\x03\x03\x00\x09cmd/x"), peer)
                gw.sendto(snp.frame(snp.PUBLISH, bytes([snp.flags(qos=0)]) + b"\x03\x03\x00\x00kept"), peer)
            gw.sendto(snp.frame(snp.PINGRESP), peer)
    return peer
