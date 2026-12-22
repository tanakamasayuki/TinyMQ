"""What is published below "tinymq/" is printed, and "tinymq/led" switches the LED."""

from helpers.example_check import pc_broker, pc_client, start


def test_clientsubscribe(dut, tmp_path):
    with pc_broker(tmp_path) as port:
        d, _ = start(dut)
        d.expect(r"^subscribed$", 30)
        pc = pc_client(port)
        # SUBSCRIBE may still be on its way when "subscribed" is printed
        for _ in range(10):
            pc.publish("tinymq/hello", "world", qos=1)
            try:
                d.expect(r"^tinymq/hello = world$", 1)
                break
            except TimeoutError:
                pass
        else:
            raise AssertionError("nothing arrived")
        pc.publish("tinymq/led", "on", qos=1)
        d.expect(r"^LED on$")
        pc.publish("tinymq/led", "off", qos=1)
        d.expect(r"^LED off$")
        pc.close()
