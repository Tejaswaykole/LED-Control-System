# Protocol & State Contract Specification (Baseline Outline)

> **Status:** Phase 1 Architectural Contract (No runtime implementation yet; schemas will be formalized in `shared/schemas/` during Phases 2–6).

## 1. Design Goal
All three runtime components (`app/`, `firmware/`, `cloud/`) exchange **transport-agnostic JSON messages**. Whether a command travels over Local WebSocket/HTTP (Phase 5) or Cloud WSS/MQTT (Phase 6), the payload structure remains identical.

---

## 2. Canonical Device State Model

| Field | Type | Range / Values | Description |
| :--- | :--- | :--- | :--- |
| `deviceId` | `string` | UUID or MAC-derived ID | Unique controller identifier |
| `power` | `boolean` | `true` \| `false` | Master output state |
| `brightness` | `integer` | `0` – `255` | Global brightness scalar |
| `mode` | `integer` | `0` – `5` (6 modes) | Active lighting mode ID |
| `color` | `object` | `{ "r": 0–255, "g": 0–255, "b": 0–255 }` | Primary RGB color |
| `speed` | `integer` | `0` – `255` | Animation speed for dynamic modes |
| `updatedAt` | `string` | ISO-8601 timestamp | Last state mutation timestamp |

---

## 3. Six Lighting Modes (Conceptual IDs for Phase 4)

The lighting engine will support exactly **six** core modes, identified by stable numeric IDs (`0–5`):
- `0`: Static / Solid Color
- `1`: Breathe / Pulse
- `2`: Rainbow Cycle
- `3`: Chase / Comet
- `4`: Twinkle / Sparkle
- `5`: Wave / Ambient Gradient

*(Exact visual parameters and transition behaviors will be finalized and implemented in Phase 4.)*

---

## 4. Command Envelope (Draft)

```json
{
  "type": "set_state",
  "requestId": "req-uuid-v4",
  "payload": {
    "power": true,
    "brightness": 180,
    "mode": 2,
    "color": { "r": 0, "g": 170, "b": 255 },
    "speed": 128
  }
}
```

### Validation Rules
- Unknown fields must be ignored or rejected cleanly without crashing the ESP32.
- Numeric values out of range must be clamped or rejected with a structured error response (`400` / `INVALID_PAYLOAD`).
