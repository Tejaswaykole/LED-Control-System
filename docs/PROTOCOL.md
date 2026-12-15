# Protocol & State Contract Specification (Baseline Outline)

> **Status:** Phase 1 Architectural Contract (No runtime implementation yet; formal JSON schemas will be added to `shared/schemas/` in Phases 2–6).

## 1. Design Goal
All runtime components—**Mobile App**, **Web App** (`app/`), **ESP32 Firmware** (`firmware/`), and **Cloud Backend** (`cloud/`)—exchange **transport-agnostic JSON messages**. Whether a command travels over Local LAN WebSocket/HTTP, ESP32 SoftAP Fallback (Phase 5), or Cloud TLS/WSS/MQTT (Phase 6), the payload structure remains identical.

---

## 2. Canonical Device State Model

| Field | Type | Range / Values | Description |
| :--- | :--- | :--- | :--- |
| `deviceId` | `string` | UUID or MAC-derived ID | Unique ESP32 controller identifier |
| `power` | `boolean` | `true` \| `false` | Master output state |
| `brightness` | `integer` | `0` – `255` | Global brightness scalar (bounded by Phase 3 power safety limit) |
| `mode` | `integer` | `1` – `6` | Active lighting mode ID (see Section 3) |
| `subEffectId` | `integer` | Mode-dependent | Selected animation/theme ID (e.g., `1–10` in Mode 3, `1–30` in Mode 5, or reactive effect in Mode 6) |
| `color` | `object` | `{ "r": 0–255, "g": 0–255, "b": 0–255 }` | Primary RGB color (used by applicable modes) |
| `speed` | `integer` | `0` – `255` | Animation speed for dynamic modes |
| `musicReactive` | `object` | `{ "autoCycle": bool, "cycleIntervalSec": int, "sensitivity": 0–255 }` | KY-037 music-reactive auto-cycle vs. manual selection & gain settings |
| `lastInputSource` | `string` | `"mobile"` \| `"web"` \| `"touch"` \| `"system"` | Tracks whether the last change came from an app or capacitive touch |
| `updatedAt` | `string` | ISO-8601 timestamp | Last state mutation timestamp |

---

## 3. Six Lighting Modes (Confirmed Specification)

The lighting engine supports **six** core modes (`1–6`), switchable via Mobile App, Web App, or physical **capacitive touch** on the ESP32:

| Mode ID | Name | Key Capabilities / Parameters |
| :---: | :--- | :--- |
| **1** | **RGB Effects** | Classic RGB color transitions, gradients, and multi-color effects (`subEffectId`, `speed`, `color`). |
| **2** | **Decorative Indoor Light Shows** | Choreographed multi-segment indoor light shows leveraging the **92-pixel square perimeter** (`subEffectId`, `speed`). |
| **3** | **Ten Game-Inspired Animations** | **10** distinct game-inspired animations (`subEffectId`: `1–10`), perimeter-mapped (`speed`, `brightness`). |
| **4** | **Twinkle Stars** | Starfield / sparkle distributions with configurable density and fade (`speed`, `color`, `brightness`). |
| **5** | **Thirty Ambient Color Themes** | **30** curated ambient color palettes/themes (`subEffectId`: `1–30`), smooth ambient blending. |
| **6** | **KY-037 Music Reactive Mode** | Real-time audio-reactive visuals driven by the **KY-037** sound sensor. Supports **automatic cycling** through reactive sub-effects (`autoCycle: true`) and **manual effect selection** (`autoCycle: false`, `subEffectId`). |

---

## 4. 92-Pixel Square Perimeter Calibration Contract

Because the **92-pixel** LED strip is mounted as a **square perimeter**, spatial/edge-aware modes (Modes 2, 3, and 6) depend on a calibration profile stored on the ESP32 and configurable from the Web/Mobile UI:

| Field | Type | Description |
| :--- | :--- | :--- |
| `totalPixels` | `integer` | Confirmed `92` pixels |
| `startCorner` | `integer` (`0–3`) | Physical corner index where pixel `0` begins |
| `direction` | `string` | `"cw"` (clockwise) or `"ccw"` (counter-clockwise) |
| `pixelOffset` | `integer` (`0–91`) | Fine rotational offset to align corners with the physical frame |
| `edgeLengths` | `integer[4]` | Pixel count per side (sum = `92`, e.g., `[23, 23, 23, 23]` or calibrated physical counts) |

---

## 5. Command Envelope (Draft)

```json
{
  "type": "set_state",
  "requestId": "req-uuid-v4",
  "payload": {
    "power": true,
    "brightness": 180,
    "mode": 6,
    "subEffectId": 2,
    "musicReactive": {
      "autoCycle": false,
      "cycleIntervalSec": 30,
      "sensitivity": 160
    }
  }
}
```

### Validation & Sync Rules
- Unknown fields must be ignored or rejected cleanly without crashing the ESP32.
- Out-of-range numeric values must be clamped or rejected with a structured error (`400` / `INVALID_PAYLOAD`).
- Physical **capacitive touch** mode switches mutate state on the ESP32 (`lastInputSource: "touch"`) and push a `state_update` event to connected LAN and Cloud clients.
