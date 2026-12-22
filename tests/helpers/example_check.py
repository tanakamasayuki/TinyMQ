"""For the tests of the examples (tests/examples/*): starts one and finds its address."""

import os
import subprocess
import sys
import time
from contextlib import contextmanager
from pathlib import Path

from helpers import target
from helpers.line_dut import LineDut
from helpers.mosquitto import mosquitto
from helpers.paho_peer import PahoPeer

SYNC = Path(__file__).resolve().parents[1] / "tools" / "sync_examples.py"


def assert_copy_current():
    proc = subprocess.run([sys.executable, str(SYNC), "--check"], capture_output=True, text=True)
    assert proc.returncode == 0, proc.stdout + proc.stderr


def is_esp32(dut):
    port = str(getattr(dut.serial.proc, "port", ""))
    return any(v == port for k, v in os.environ.items() if k.startswith("TEST_SERIAL_PORT_ESP32"))


def reset_esp32(d):
    """Restarts an ESP32 through RTS (EN low, DTR high would select download
    mode); `d` is a LineDut. The S3 was seen not running its sketch after the
    upload. What the earlier boot printed is read and dropped first, so it is
    not taken for the new boot's lines."""
    while True:
        try:
            d._next_line(0.5)
        except Exception:
            break
    d.backlog.clear()
    port = d.dut.serial.proc
    port.dtr = False
    port.rts = True
    time.sleep(0.1)
    port.rts = False


def started(d, pattern, timeout=120):
    """Sends the byte the copy waits for until a line matches `pattern`."""
    deadline = time.time() + timeout
    while True:
        d.send("")
        try:
            return d.expect(pattern, 2)
        except TimeoutError:
            if time.time() > deadline:
                raise


def start(dut, broker=False):
    """The running example as (LineDut, its address). target.HOST is set to
    the address, so PahoPeer and SnPeer find a broker example."""
    assert_copy_current()
    d = LineDut(dut)
    if is_esp32(dut):
        reset_esp32(d)
    # the first boot of BrokerPersist formats the flash, but only after this
    ip = started(d, r"Broker at (\S+)" if broker else r"Address: (\S+)").group(1)
    if broker:
        target.HOST = ip
    return d, ip


def connect_retry(make, timeout=10):
    """make() until it connects: a sketch prints its address before it listens."""
    deadline = time.time() + timeout
    while True:
        try:
            return make()
        except (OSError, TimeoutError):
            if time.time() > deadline:
                raise
            time.sleep(0.5)


def client_of(d_ip_port=1883, client_id="pc-example", **kw):
    """A paho client of the broker example."""
    return connect_retry(lambda: PahoPeer(d_ip_port, client_id=client_id, **kw))


@contextmanager
def pc_broker(tmp_path, **kw):
    """mosquitto where the client examples look for it (TEST_HOST_IP, port
    1883), and a paho client of it. Start it before the example."""
    with mosquitto(tmp_path, bind="0.0.0.0", port=1883, **kw) as (port, _):
        yield port


def pc_client(port, client_id="pc-example", **kw):
    return PahoPeer(port, client_id=client_id, host="127.0.0.1", **kw)
