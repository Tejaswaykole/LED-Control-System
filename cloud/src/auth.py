import hashlib
import hmac
import secrets
import time
from dataclasses import dataclass
from typing import Dict, Optional

import jwt
from fastapi import HTTPException, status


def hash_secret(secret: str, salt: Optional[str] = None) -> str:
    use_salt = salt or secrets.token_hex(16)
    digest = hashlib.pbkdf2_hmac("sha256", secret.encode("utf-8"), use_salt.encode("utf-8"), 100_000)
    return f"{use_salt}${digest.hex()}"


def verify_secret(secret: str, stored_hash: str) -> bool:
    if "$" not in stored_hash:
        return False
    salt, _ = stored_hash.split("$", 1)
    candidate = hash_secret(secret, salt)
    return hmac.compare_digest(candidate, stored_hash)


@dataclass
class OwnerAccount:
    owner_id: str
    email: str
    password_hash: str
    display_name: str


class SingleOwnerAuthService:
    """Enforces single-owner enrollment, password hashing, and JWT sessions."""

    def __init__(self, jwt_secret: str, token_ttl_seconds: int = 3600) -> None:
        self._jwt_secret = jwt_secret
        self._token_ttl = token_ttl_seconds
        self._owner: Optional[OwnerAccount] = None
        self._revoked_tokens: set[str] = set()

    def register_owner(self, email: str, password: str, display_name: str = "Owner") -> OwnerAccount:
        if self._owner is not None:
            raise HTTPException(
                status_code=status.HTTP_403_FORBIDDEN,
                detail="Single-owner registration is closed; an owner already exists.",
            )
        owner = OwnerAccount(
            owner_id=f"owner-{secrets.token_hex(8)}",
            email=email.lower().strip(),
            password_hash=hash_secret(password),
            display_name=display_name,
        )
        self._owner = owner
        return owner

    def login(self, email: str, password: str) -> Dict[str, object]:
        if self._owner is None or self._owner.email != email.lower().strip():
            raise HTTPException(status_code=status.HTTP_401_UNAUTHORIZED, detail="Invalid credentials.")
        if not verify_secret(password, self._owner.password_hash):
            raise HTTPException(status_code=status.HTTP_401_UNAUTHORIZED, detail="Invalid credentials.")
        return self._issue_tokens(self._owner)

    def refresh(self, token: str) -> Dict[str, object]:
        owner_id = self.verify_access_token(token)
        if self._owner is None or self._owner.owner_id != owner_id:
            raise HTTPException(status_code=status.HTTP_401_UNAUTHORIZED, detail="Owner not found.")
        return self._issue_tokens(self._owner)

    def logout(self, token: str) -> None:
        self._revoked_tokens.add(token)

    def verify_access_token(self, token: str) -> str:
        if token in self._revoked_tokens:
            raise HTTPException(status_code=status.HTTP_401_UNAUTHORIZED, detail="Session revoked.")
        try:
            payload = jwt.decode(token, self._jwt_secret, algorithms=["HS256"])
        except jwt.PyJWTError as exc:
            raise HTTPException(status_code=status.HTTP_401_UNAUTHORIZED, detail="Invalid or expired token.") from exc
        sub = payload.get("sub")
        if not isinstance(sub, str) or self._owner is None or sub != self._owner.owner_id:
            raise HTTPException(status_code=status.HTTP_401_UNAUTHORIZED, detail="Unauthorized owner.")
        return sub

    def _issue_tokens(self, owner: OwnerAccount) -> Dict[str, object]:
        now = int(time.time())
        access_token = jwt.encode(
            {"sub": owner.owner_id, "email": owner.email, "iat": now, "exp": now + self._token_ttl},
            self._jwt_secret,
            algorithm="HS256",
        )
        return {
            "access_token": access_token,
            "token_type": "bearer",
            "expires_in": self._token_ttl,
            "owner": {"id": owner.owner_id, "email": owner.email, "display_name": owner.display_name},
        }
