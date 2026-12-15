# ESP32 Firmware (`firmware/`)

> **Status:** Placeholder (Scheduled for **Phase 3: ESP32 Firmware & Hardware Integration** & **Phase 4: Lighting Engine & Six Lighting Modes**)

## Responsibility
- Hardware abstraction and NeoPixel (WS2812B / SK6812) LED strip driver integration.
- Non-blocking lighting engine supporting six distinct lighting modes (Phase 4).
- Local network server / WebSocket / mDNS responder (Phase 5) and cloud client / MQTT/WSS bridge (Phase 6).
- Safe configuration and secret separation (never hardcoding Wi-Fi or API credentials in tracked files).

## Planned Structure
- `src/` — Firmware entry point and modular subsystems.
- `include/` — Header files and hardware pin/board configuration templates.
- `lib/` — Local or vendored hardware libraries.
- `test/` — Embedded unit tests and native host tests.
