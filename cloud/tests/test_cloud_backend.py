from pathlib import Path
import sys
import time
from fastapi.testclient import TestClient

CLOUD_ROOT = Path(__file__).resolve().parents[1]
if str(CLOUD_ROOT) not in sys.path:
    sys.path.insert(0, str(CLOUD_ROOT))

from src.commands import CommandLifecycleService
from src.config import CloudSettings
from src.main import create_app
from src.models import CommandLifecycleStatus
from src.mqtt_bridge import MqttTlsBridge
from src.pairing import DevicePairingService


def _register_and_login(client: TestClient):
    reg = client.post(
        "/api/cloud/v1/auth/register",
        json={"email": "owner@example.com", "password": "StrongPassword123!", "display_name": "Tejas"},
    )
    assert reg.status_code == 200
    login = client.post(
        "/api/cloud/v1/auth/login",
        json={"email": "owner@example.com", "password": "StrongPassword123!"},
    )
    assert login.status_code == 200
    return login.json()["access_token"]


def test_single_owner_auth_and_isolation():
    app = create_app(CloudSettings(jwt_secret="test-secret-key-32-chars-minimum"))
    client = TestClient(app)

    token = _register_and_login(client)

    # Second registration must be blocked (single-owner constraint)
    second = client.post(
        "/api/cloud/v1/auth/register",
        json={"email": "attacker@example.com", "password": "StrongPassword123!"},
    )
    assert second.status_code == 403

    # Invalid login rejected
    bad_login = client.post(
        "/api/cloud/v1/auth/login",
        json={"email": "owner@example.com", "password": "WrongPassword"},
    )
    assert bad_login.status_code == 401

    # Unauthorized route rejected
    unauth = client.post("/api/cloud/v1/pairing/start", json={"device_id": "esp32-led-92px"})
    assert unauth.status_code == 401

    # Refresh works, then logout revokes token
    ref = client.post("/api/cloud/v1/auth/refresh", headers={"Authorization": f"Bearer {token}"})
    assert ref.status_code == 200
    client.post("/api/cloud/v1/auth/logout", headers={"Authorization": f"Bearer {token}"})
    after_logout = client.post(
        "/api/cloud/v1/pairing/start",
        json={"device_id": "esp32-led-92px"},
        headers={"Authorization": f"Bearer {token}"},
    )
    assert after_logout.status_code == 401


def test_pairing_lifecycle_security_and_revocation():
    svc = DevicePairingService(ttl_seconds=60, max_attempts=3)
    start = svc.start_pairing("owner-1", "esp32-led-92px", now=1000.0)
    code = str(start["pairing_code"])

    # Invalid code increments attempts & locks after max_attempts
    for i in range(3):
        try:
            svc.confirm_pairing("owner-1", "esp32-led-92px", "BADCOD", now=1010.0)
            assert False, "Expected invalid pairing code error"
        except Exception:
            pass
    try:
        svc.confirm_pairing("owner-1", "esp32-led-92px", code, now=1015.0)
        assert False, "Expected 429 lockout"
    except Exception as exc:
        assert getattr(exc, "status_code", None) == 429

    # Expired pairing
    start2 = svc.start_pairing("owner-1", "esp32-led-92px", now=2000.0)
    try:
        svc.confirm_pairing("owner-1", "esp32-led-92px", str(start2["pairing_code"]), now=2100.0)
        assert False, "Expected expiration"
    except Exception as exc:
        assert getattr(exc, "status_code", None) == 410

    # Valid pairing + duplicate rejection + revocation
    start3 = svc.start_pairing("owner-1", "esp32-led-92px", now=3000.0)
    confirmed = svc.confirm_pairing("owner-1", "esp32-led-92px", str(start3["pairing_code"]), now=3010.0)
    dev_tok = str(confirmed["device_token"])
    assert svc.verify_device_token("esp32-led-92px", dev_tok) is True

    try:
        svc.start_pairing("owner-1", "esp32-led-92px", now=3020.0)
        assert False, "Expected duplicate registration conflict"
    except Exception as exc:
        assert getattr(exc, "status_code", None) == 409

    svc.revoke_device("owner-1", "esp32-led-92px")
    assert svc.verify_device_token("esp32-led-92px", dev_tok) is False


def test_commands_state_sync_and_mqtt_acls():
    app = create_app(CloudSettings(jwt_secret="test-secret-key-32-chars-minimum"))
    client = TestClient(app)
    token = _register_and_login(client)
    hdr = {"Authorization": f"Bearer {token}"}

    # Pair device
    p = client.post("/api/cloud/v1/pairing/start", json={"device_id": "esp32-led-92px"}, headers=hdr).json()
    conf = client.post(
        "/api/cloud/v1/pairing/confirm",
        json={"device_id": "esp32-led-92px", "pairing_code": p["pairing_code"]},
        headers=hdr,
    ).json()
    dev_hdr = {"X-Device-Token": conf["device_token"]}

    # Offline device command returns OFFLINE
    off_cmd = client.post(
        "/api/cloud/v1/devices/esp32-led-92px/commands",
        json={"command_id": "cmd-off-1", "command_type": "set_power", "payload": {"power": True}},
        headers=hdr,
    )
    assert off_cmd.status_code == 200
    assert off_cmd.json()["status"] == "OFFLINE"

    # Device reports state (becomes online)
    rep = client.post(
        "/api/cloud/v1/devices/esp32-led-92px/reported",
        json={"reported_state": {"power": True, "mode": 2}, "reported_revision": 10},
        headers=dev_hdr,
    )
    assert rep.status_code == 200
    assert rep.json()["accepted"] is True

    # Stale reported state (revision 8 < 10) rejected
    stale = client.post(
        "/api/cloud/v1/devices/esp32-led-92px/reported",
        json={"reported_state": {"power": False, "mode": 1}, "reported_revision": 8},
        headers=dev_hdr,
    )
    assert stale.json()["accepted"] is False

    # Online command publishes to MQTT and acknowledges
    on_cmd = client.post(
        "/api/cloud/v1/devices/esp32-led-92px/commands",
        json={"command_id": "cmd-on-1", "command_type": "set_brightness", "payload": {"brightness": 155}},
        headers=hdr,
    )
    assert on_cmd.json()["status"] == "PUBLISHED"
    assert len(app.state.mqtt.published) == 1

    ack = client.post(
        "/api/cloud/v1/devices/esp32-led-92px/ack",
        json={"command_id": "cmd-on-1", "status": "ACKNOWLEDGED"},
        headers=dev_hdr,
    )
    assert ack.json()["status"] == "ACKNOWLEDGED"

    # Command expiration check
    cmd_svc = CommandLifecycleService()
    rec = cmd_svc.submit("cmd-exp", "esp32-led-92px", "owner-1", "set_mode", {"mode": 3}, 10, True, now=100.0)
    assert rec.status == CommandLifecycleStatus.PUBLISHED
    expired = cmd_svc.get("cmd-exp", now=120.0)
    assert expired is not None and expired.status == CommandLifecycleStatus.EXPIRED

    # MQTT topic ACL enforcement
    assert MqttTlsBridge.is_device_authorized_for_topic("devA", "led-control/devA/commands", "subscribe")
    assert not MqttTlsBridge.is_device_authorized_for_topic("devA", "led-control/devB/commands", "subscribe")
    assert not MqttTlsBridge.is_device_authorized_for_topic("devA", "led-control/devA/commands", "publish")
    assert MqttTlsBridge.is_device_authorized_for_topic("devA", "led-control/devA/ack", "publish")


def test_supabase_rls_migration_exists_and_has_policies():
    sql = (CLOUD_ROOT / "supabase" / "migrations" / "0001_initial_schema.sql").read_text(encoding="utf-8")
    assert "ENABLE ROW LEVEL SECURITY" in sql
    assert "device_credentials_deny_all" in sql
    assert "enforce_single_owner" in sql


def test_duplicate_command_idempotency_and_invalid_payload():
    app = create_app(CloudSettings(jwt_secret="test-secret-key-32-chars-minimum"))
    client = TestClient(app)
    token = _register_and_login(client)
    hdr = {"Authorization": f"Bearer {token}"}

    p = client.post("/api/cloud/v1/pairing/start", json={"device_id": "esp32-led-92px"}, headers=hdr).json()
    conf = client.post(
        "/api/cloud/v1/pairing/confirm",
        json={"device_id": "esp32-led-92px", "pairing_code": p["pairing_code"]},
        headers=hdr,
    ).json()
    dev_hdr = {"X-Device-Token": conf["device_token"]}

    client.post(
        "/api/cloud/v1/devices/esp32-led-92px/reported",
        json={"reported_state": {"power": True, "mode": 1}, "reported_revision": 1},
        headers=dev_hdr,
    )

    # Duplicate command_id publishes only once
    cmd_body = {"command_id": "cmd-dup-1", "command_type": "set_mode", "payload": {"mode": 3}}
    r1 = client.post("/api/cloud/v1/devices/esp32-led-92px/commands", json=cmd_body, headers=hdr)
    r2 = client.post("/api/cloud/v1/devices/esp32-led-92px/commands", json=cmd_body, headers=hdr)
    assert r1.status_code == 200 and r2.status_code == 200
    assert r1.json()["command_id"] == r2.json()["command_id"]

    # Invalid mode 9 rejected with 400
    bad = client.post(
        "/api/cloud/v1/devices/esp32-led-92px/commands",
        json={"command_id": "cmd-bad-1", "command_type": "set_mode", "payload": {"mode": 9}},
        headers=hdr,
    )
    assert bad.status_code == 400
