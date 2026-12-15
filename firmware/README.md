# ESP32 Firmware (`firmware/`)

> **Status:** Placeholder (Scheduled for **Phase 3: ESP32 Firmware & Hardware Integration** & **Phase 4: Lighting Engine & Six Lighting Modes**)

## Responsibility
- Hardware abstraction for the **ESP32**, **92-pixel square perimeter** LED strip, **KY-037** sound sensor, and **capacitive touch** mode-switching input.
- LED chipset, operating voltage, color order, and GPIO pinout **must be verified on physical hardware in Phase 3** before driver selection or wiring.
- Non-blocking lighting engine (Phase 4) supporting all 6 modes, 92-pixel perimeter calibration, KY-037 auto-cycling & manual effect selection, and capacitive touch state sync.
- Local-first HTTP/WebSocket + mDNS + **SoftAP fallback** (Phase 5) and encrypted cloud client (Phase 6).
- Strict secret separation (never hardcoding Wi-Fi, SoftAP, or cloud credentials in tracked files).

## Planned Structure
- `src/` — Firmware entry point and modular subsystems.
- `include/` — Header files and verified hardware pin/board configuration templates.
- `lib/` — Local or vendored hardware libraries.
- `test/` — Embedded unit tests and native host tests.
