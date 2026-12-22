"""Its own message comes back with the user property, and carries an expiry."""

import paho.mqtt.client as mqtt

from helpers.example_check import pc_broker, pc_client, start


def test_clientmqtt5(dut, tmp_path):
    with pc_broker(tmp_path) as port:
        pc = pc_client(port, protocol=mqtt.MQTTv5)
        pc.subscribe("tinymq/v5")
        d, _ = start(dut)
        m = pc.expect(60)
        assert m.payload == b"21.5"
        assert m.properties.UserProperty == [("unit", "C")]
        assert 0 < m.properties.MessageExpiryInterval <= 60
        d.expect(r"^21\.5  unit: C$")
        pc.close()
