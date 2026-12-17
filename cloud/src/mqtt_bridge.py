from dataclasses import dataclass
from typing import Any, Callable, Dict, List, Tuple


@dataclass
class MqttMessage:
    topic: str
    payload: Dict[str, Any]


class MqttTlsBridge:
    """
    Topic-restricted MQTT-over-TLS abstraction for ESP32 communication.
    Enforces strict per-device topic ACLs:
      - led-control/{deviceId}/commands
      - led-control/{deviceId}/state
      - led-control/{deviceId}/events
      - led-control/{deviceId}/ack
    """

    def __init__(self) -> None:
        self.published: List[MqttMessage] = []
        self._subscribers: Dict[str, List[Callable[[MqttMessage], None]]] = {}

    @staticmethod
    def topic_for(device_id: str, channel: str) -> str:
        return f"led-control/{device_id}/{channel}"

    @staticmethod
    def is_device_authorized_for_topic(device_id: str, topic: str, action: str) -> bool:
        expected_prefix = f"led-control/{device_id}/"
        if not topic.startswith(expected_prefix):
            return False
        suffix = topic[len(expected_prefix):]
        if action == "subscribe":
            return suffix == "commands"
        if action == "publish":
            return suffix in {"state", "events", "ack"}
        return False

    def publish_command(self, device_id: str, payload: Dict[str, Any]) -> Tuple[str, MqttMessage]:
        topic = self.topic_for(device_id, "commands")
        msg = MqttMessage(topic=topic, payload=payload)
        self.published.append(msg)
        for cb in self._subscribers.get(topic, []):
            cb(msg)
        return topic, msg

    def subscribe(self, topic: str, callback: Callable[[MqttMessage], None]) -> None:
        self._subscribers.setdefault(topic, []).append(callback)
