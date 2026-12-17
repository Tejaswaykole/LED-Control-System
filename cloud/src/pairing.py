import secrets
import time
from dataclasses import dataclass
from typing import Dict, Optional

from fastapi import HTTPException, status

from .auth import hash_secret, verify_secret


@dataclass
class PairingSession:
    owner_id: str
    device_id: str
    code_hash: str
    expires_at: float
    attempts: int = 0
    max_attempts: int = 5
    used: bool = False


@dataclass
class PairedDevice:
    device_id: str
    owner_id: str
    credential_hash: str
    revoked: bool = False


class DevicePairingService:
    """Manages short-lived pairing codes, attempt limits, and per-device credentials."""

    def __init__(self, ttl_seconds: int = 300, max_attempts: int = 5) -> None:
        self._ttl = ttl_seconds
        self._max_attempts = max_attempts
        self._sessions: Dict[str, PairingSession] = {}
        self._devices: Dict[str, PairedDevice] = {}

    def start_pairing(self, owner_id: str, device_id: str, now: Optional[float] = None) -> Dict[str, object]:
        ts = now if now is not None else time.time()
        existing = self._devices.get(device_id)
        if existing is not None and not existing.revoked:
            raise HTTPException(
                status_code=status.HTTP_409_CONFLICT,
                detail="Device is already registered. Revoke or reset before re-pairing.",
            )
        raw_code = secrets.token_hex(3).upper()  # 6-char temporary pairing code
        self._sessions[device_id] = PairingSession(
            owner_id=owner_id,
            device_id=device_id,
            code_hash=hash_secret(raw_code),
            expires_at=ts + self._ttl,
            max_attempts=self._max_attempts,
        )
        return {"device_id": device_id, "pairing_code": raw_code, "expires_in": self._ttl}

    def confirm_pairing(
        self, owner_id: str, device_id: str, pairing_code: str, now: Optional[float] = None
    ) -> Dict[str, object]:
        ts = now if now is not None else time.time()
        session = self._sessions.get(device_id)
        if session is None or session.owner_id != owner_id:
            raise HTTPException(status_code=status.HTTP_404_NOT_FOUND, detail="Pairing session not found.")
        if session.used:
            raise HTTPException(status_code=status.HTTP_400_BAD_REQUEST, detail="Pairing code already used.")
        if ts > session.expires_at:
            raise HTTPException(status_code=status.HTTP_410_GONE, detail="Pairing code expired.")
        if session.attempts >= session.max_attempts:
            raise HTTPException(status_code=status.HTTP_429_TOO_MANY_REQUESTS, detail="Too many pairing attempts.")

        if not verify_secret(pairing_code.strip().upper(), session.code_hash):
            session.attempts += 1
            raise HTTPException(status_code=status.HTTP_401_UNAUTHORIZED, detail="Invalid pairing code.")

        session.used = True
        device_secret = f"dev_{secrets.token_urlsafe(24)}"
        self._devices[device_id] = PairedDevice(
            device_id=device_id,
            owner_id=owner_id,
            credential_hash=hash_secret(device_secret),
            revoked=False,
        )
        return {"device_id": device_id, "owner_id": owner_id, "device_token": device_secret}

    def verify_device_token(self, device_id: str, device_token: str) -> bool:
        dev = self._devices.get(device_id)
        if dev is None or dev.revoked:
            return False
        return verify_secret(device_token, dev.credential_hash)

    def revoke_device(self, owner_id: str, device_id: str) -> None:
        dev = self._devices.get(device_id)
        if dev is None or dev.owner_id != owner_id:
            raise HTTPException(status_code=status.HTTP_404_NOT_FOUND, detail="Device not found.")
        dev.revoked = True

    def assert_owner(self, owner_id: str, device_id: str) -> PairedDevice:
        dev = self._devices.get(device_id)
        if dev is None or dev.owner_id != owner_id:
            raise HTTPException(status_code=status.HTTP_403_FORBIDDEN, detail="Owner does not own this device.")
        if dev.revoked:
            raise HTTPException(status_code=status.HTTP_401_UNAUTHORIZED, detail="Device credentials revoked.")
        return dev
