"""Wrong passwords are refused; "sensor" may only publish below "sensors/"."""

import time

import paho.mqtt.client as mqtt

from helpers import target
from helpers.example_check import client_of, start


def login(user, password, client_id):
    """The client and the reason the broker answered with."""
    got = []
    c = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2, client_id=client_id, protocol=mqtt.MQTTv5)
    c.username_pw_set(user, password)
    c.on_connect = lambda cl, u, f, reason, p: got.append(reason)
    c.messages = []
    c.on_message = lambda cl, u, m: c.messages.append(m)
    c.connect(target.HOST, 1883)
    c.loop_start()
    deadline = time.time() + 5
    while not got and time.time() < deadline:
        time.sleep(0.01)
    assert got, "no CONNACK"
    return c, got[0]


def test_brokerauth(dut):
    d, _ = start(dut, broker=True)
    time.sleep(1)
    bad, reason = login("admin", "wrong", "pc-bad")
    assert reason.is_failure
    bad.loop_stop()
    d.expect(r"^refused a login$")
    admin, reason = login("admin", "admin-password", "pc-admin")
    assert not reason.is_failure, reason
    sensor, reason = login("sensor", "sensor-password", "pc-sensor")
    assert not reason.is_failure, reason
    admin.subscribe("#", 1)
    time.sleep(0.5)
    sensor.publish("cmd/led", "on", qos=1)
    sensor.publish("sensors/t", "20", qos=1).wait_for_publish(5)
    time.sleep(1)
    assert [m.topic for m in admin.messages] == ["sensors/t"]
    for c in (admin, sensor):
        c.disconnect()
        c.loop_stop()
