from dataclasses import dataclass
import os


@dataclass(frozen=True)
class CloudSettings:
    env: str = os.getenv("CLOUD_ENV", "development")
    jwt_secret: str = os.getenv("CLOUD_JWT_SECRET", "dev-only-change-in-prod")
    jwt_algorithm: str = "HS256"
    token_ttl_seconds: int = 3600
    pairing_ttl_seconds: int = 300
    pairing_max_attempts: int = 5
    command_ttl_seconds: int = 30
    mqtt_broker_host: str = os.getenv("MQTT_BROKER_HOST", "localhost")
    mqtt_broker_port: int = int(os.getenv("MQTT_BROKER_PORT", "8883"))
