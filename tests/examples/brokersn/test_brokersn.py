"""MQTT over TCP and MQTT-SN over UDP meet in one topic space."""

from helpers import sn_peer as snp
from helpers.example_check import client_of, start


def test_brokersn(dut):
    d, _ = start(dut, broker=True)
    pc = client_of()
    pc.subscribe("sensors/#", 1)
    sn = snp.SnPeer(1884)
    # QoS -1 to the predefined topic 1 = "sensors/temperature", no connection
    sn.publish(1, "19.5", qos=-1, topic_type=snp.PREDEFINED)
    m = pc.expect()
    assert (m.topic, m.payload) == ("sensors/temperature", b"19.5")
    d.expect(r"^sensors/temperature = 19\.5$")
    pc.publish("room/x", "1", qos=1)
    d.expect(r"^room/x = 1$")
    sn.close()
    pc.close()
