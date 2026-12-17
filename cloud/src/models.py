from datetime import datetime
from enum import Enum
from typing import Any, Dict, Literal, Optional
from pydantic import BaseModel, Field


class CommandLifecycleStatus(str, Enum):
    CREATED = "CREATED"
    AUTHORIZED = "AUTHORIZED"
    PUBLISHED = "PUBLISHED"
    RECEIVED = "RECEIVED"
    APPLIED = "APPLIED"
    ACKNOWLEDGED = "ACKNOWLEDGED"
    REJECTED = "REJECTED"
    EXPIRED = "EXPIRED"
    FAILED = "FAILED"
    OFFLINE = "OFFLINE"


class OwnerRegisterRequest(BaseModel):
    email: str = Field(..., min_length=3)
    password: str = Field(..., min_length=8)
    display_name: str = "Owner"


class OwnerLoginRequest(BaseModel):
    email: str
    password: str


class PairingStartRequest(BaseModel):
    device_id: str = Field(..., min_length=3, max_length=64)


class PairingConfirmRequest(BaseModel):
    device_id: str = Field(..., min_length=3, max_length=64)
    pairing_code: str = Field(..., min_length=6, max_length=16)


class RemoteCommandRequest(BaseModel):
    command_id: str = Field(..., min_length=4, max_length=64)
    command_type: Literal[
        "set_power",
        "set_brightness",
        "set_mode",
        "set_effect",
        "set_theme",
        "set_music_config",
        "set_settings",
    ]
    payload: Dict[str, Any]
    ttl_seconds: int = Field(default=30, ge=5, le=300)


class DeviceAckRequest(BaseModel):
    command_id: str
    status: Literal["RECEIVED", "APPLIED", "ACKNOWLEDGED", "REJECTED", "FAILED"]
    reported_revision: Optional[int] = None
    error_message: Optional[str] = None


class ReportedStateUpdate(BaseModel):
    reported_state: Dict[str, Any]
    reported_revision: int = Field(..., ge=1)
    firmware_version: Optional[str] = None
    source: Literal["mobile", "web", "touch", "cloud", "system"] = "system"
    timestamp: Optional[datetime] = None
