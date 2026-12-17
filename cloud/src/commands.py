import time
from dataclasses import dataclass, field
from typing import Any, Dict, Optional

from fastapi import HTTPException, status

from .models import CommandLifecycleStatus


@dataclass
class CommandRecord:
    command_id: str
    device_id: str
    owner_id: str
    command_type: str
    payload: Dict[str, Any]
    status: CommandLifecycleStatus
    created_at: float
    expires_at: float
    error_message: Optional[str] = None
    acknowledged_at: Optional[float] = None
    history: list[str] = field(default_factory=list)

    def transition(self, next_status: CommandLifecycleStatus) -> None:
        self.status = next_status
        self.history.append(next_status.value)


class CommandLifecycleService:
    """Tracks idempotent remote commands with TTL expiration and device ack."""

    def __init__(self) -> None:
        self._commands: Dict[str, CommandRecord] = {}

    def submit(
        self,
        command_id: str,
        device_id: str,
        owner_id: str,
        command_type: str,
        payload: Dict[str, Any],
        ttl_seconds: int,
        device_online: bool,
        now: Optional[float] = None,
    ) -> CommandRecord:
        # Idempotency check
        if command_id in self._commands:
            return self._commands[command_id]

        self._validate_payload(command_type, payload)
        ts = now if now is not None else time.time()

        rec = CommandRecord(
            command_id=command_id,
            device_id=device_id,
            owner_id=owner_id,
            command_type=command_type,
            payload=payload,
            status=CommandLifecycleStatus.CREATED,
            created_at=ts,
            expires_at=ts + ttl_seconds,
            history=[CommandLifecycleStatus.CREATED.value],
        )
        rec.transition(CommandLifecycleStatus.AUTHORIZED)
        if not device_online:
            rec.transition(CommandLifecycleStatus.OFFLINE)
            rec.error_message = "Device is currently offline."
        else:
            rec.transition(CommandLifecycleStatus.PUBLISHED)

        self._commands[command_id] = rec
        return rec

    def acknowledge(
        self,
        device_id: str,
        command_id: str,
        next_status: str,
        error_message: Optional[str] = None,
        now: Optional[float] = None,
    ) -> CommandRecord:
        rec = self._commands.get(command_id)
        if rec is None or rec.device_id != device_id:
            raise HTTPException(status_code=status.HTTP_404_NOT_FOUND, detail="Command not found.")

        ts = now if now is not None else time.time()
        if ts > rec.expires_at:
            rec.transition(CommandLifecycleStatus.EXPIRED)
            return rec

        mapped = CommandLifecycleStatus(next_status)
        rec.transition(mapped)
        rec.error_message = error_message
        if mapped == CommandLifecycleStatus.ACKNOWLEDGED:
            rec.acknowledged_at = ts
        return rec

    def get(self, command_id: str, now: Optional[float] = None) -> Optional[CommandRecord]:
        rec = self._commands.get(command_id)
        if rec is None:
            return None
        ts = now if now is not None else time.time()
        if (
            rec.status in {CommandLifecycleStatus.PUBLISHED, CommandLifecycleStatus.RECEIVED}
            and ts > rec.expires_at
        ):
            rec.transition(CommandLifecycleStatus.EXPIRED)
        return rec

    @staticmethod
    def _validate_payload(command_type: str, payload: Dict[str, Any]) -> None:
        if command_type == "set_brightness":
            b = payload.get("brightness")
            if not isinstance(b, int) or b < 0 or b > 255:
                raise HTTPException(status_code=400, detail="brightness must be integer 0..255")
        elif command_type == "set_mode":
            m = payload.get("mode")
            if not isinstance(m, int) or m < 1 or m > 6:
                raise HTTPException(status_code=400, detail="mode must be integer 1..6")
        elif command_type == "set_theme":
            t = payload.get("themeId")
            if not isinstance(t, int) or t < 1 or t > 30:
                raise HTTPException(status_code=400, detail="themeId must be integer 1..30")
