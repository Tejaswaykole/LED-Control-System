import time
from dataclasses import dataclass, field
from typing import Any, Dict, Optional


@dataclass
class DeviceShadow:
    device_id: str
    online: bool = False
    mqtt_connected: bool = False
    last_seen_at: Optional[float] = None
    firmware_version: str = "unknown"
    desired_state: Dict[str, Any] = field(default_factory=dict)
    reported_state: Dict[str, Any] = field(default_factory=dict)
    reported_revision: int = 0


class StateSyncService:
    """Manages desired vs reported state and presence for ESP32 devices."""

    def __init__(self, heartbeat_timeout_seconds: int = 60) -> None:
        self._shadows: Dict[str, DeviceShadow] = {}
        self._heartbeat_timeout = heartbeat_timeout_seconds

    def get_or_create(self, device_id: str) -> DeviceShadow:
        if device_id not in self._shadows:
            self._shadows[device_id] = DeviceShadow(device_id=device_id)
        return self._shadows[device_id]

    def set_presence(
        self, device_id: str, online: bool, mqtt_connected: bool, now: Optional[float] = None
    ) -> DeviceShadow:
        shadow = self.get_or_create(device_id)
        ts = now if now is not None else time.time()
        shadow.online = online
        shadow.mqtt_connected = mqtt_connected
        if online:
            shadow.last_seen_at = ts
        return shadow

    def is_online(self, device_id: str, now: Optional[float] = None) -> bool:
        shadow = self._shadows.get(device_id)
        if shadow is None or not shadow.online or shadow.last_seen_at is None:
            return False
        ts = now if now is not None else time.time()
        return (ts - shadow.last_seen_at) <= self._heartbeat_timeout

    def update_desired(self, device_id: str, desired_patch: Dict[str, Any]) -> DeviceShadow:
        shadow = self.get_or_create(device_id)
        shadow.desired_state.update(desired_patch)
        return shadow

    def apply_reported(
        self,
        device_id: str,
        reported_state: Dict[str, Any],
        reported_revision: int,
        firmware_version: Optional[str] = None,
        now: Optional[float] = None,
    ) -> bool:
        shadow = self.get_or_create(device_id)
        if reported_revision < shadow.reported_revision:
            # Stale reported state rejected
            return False
        shadow.reported_revision = reported_revision
        shadow.reported_state = dict(reported_state)
        if firmware_version:
            shadow.firmware_version = firmware_version
        ts = now if now is not None else time.time()
        shadow.online = True
        shadow.mqtt_connected = True
        shadow.last_seen_at = ts
        return True
