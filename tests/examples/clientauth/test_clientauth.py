"""It logs in to a broker that asks for a password."""

from helpers.example_check import pc_broker, start
from helpers.mosquitto import make_password_file


def test_clientauth(dut, tmp_path):
    users = tmp_path / "users"
    make_password_file(users, {"user": "password"})
    with pc_broker(tmp_path, allow_anonymous=False, extra_conf=f"password_file {users}"):
        d, _ = start(dut)
        d.expect(r"^logged in$", 30)
