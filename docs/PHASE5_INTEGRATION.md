# Phase 5 Integration Requirements (Local Network Communication)

> **Status:** Preparation Contract from Phase 4 (Do not implement networking in Phase 4).

## 1. Canonical Mode & Effect Identifiers (Compatible with Phase 2 UI)

| Mode ID | Firmware Enum | Sub-Effect Range | Notes |
| :---: | :--- | :---: | :--- |
| `1` | `PrimaryMode::RGB_EFFECTS` | `1..8` | 8 RGB effects |
| `2` | `PrimaryMode::INDOOR_SHOWS` | `1..10` | 10 decorative indoor scenes |
| `3` | `PrimaryMode::GAME_ANIMATIONS` | `1..10` | 10 game-inspired animations (auto-sequence or manual) |
| `4` | `PrimaryMode::TWINKLE_STARS` | `1..4` | Calm night-sky twinkle |
| `5` | `PrimaryMode::AMBIENT_THEMES` | `1..30` | 30 curated ambient themes (matching `app/shared/catalog.ts`) |
| `6` | `PrimaryMode::MUSIC_REACTIVE` | `1..4` | 4 KY-037 effects (`VU_METER`, `SOUND_WAVE`, `APPROXIMATE_BEAT_PULSE`, `AMBIENT_AUDIO`) |

## 2. State & Command Mapping for Phase 5 Transport
Phase 5's local HTTP REST + WebSocket server must bind JSON payloads (defined in `shared/schemas/device-state.schema.json`) directly to `LightingEngine`, `BrightnessManager`, and `PixelMapping`:
- `power` -> `LightingEngine::setPower(power, nowMs)`
- `brightness` (`0..255`) -> `BrightnessManager::setTarget(brightness)` (clamped by `BRIGHTNESS_MAX_CEILING`)
- `mode` (`1..6`) -> `LightingEngine::selectMode(mode, nowMs)`
- `subEffectId` -> `LightingEngine::selectSubEffect(subEffectId, nowMs)`
- `color` (`r,g,b`) -> `LightingEngine::setPrimaryColor({r,g,b})`
- `speed` (`0..255`) -> `LightingEngine::setSpeed(speed)`
- `musicReactive.{autoCycle,cycleIntervalSec,sensitivity}` -> `LightingEngine::setMusicConfig(...)`
- `calibration` -> `PixelMapping::applyCalibration(...)`
- Touch-triggered mode changes (`cycleModeByTouch`) must emit a WebSocket `state_update` event with `lastInputSource: "touch"` so Mobile and Web UI stay synchronized.
