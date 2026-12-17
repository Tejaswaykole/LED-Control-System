# Local Network API & Connectivity Specification (Phase 5)

## 1. Architecture
Mobile (`app/mobile/`) and Web (`app/web/`) share a single TypeScript client (`app/shared/localTransport.ts`) that communicates with the ESP32 over Local Wi-Fi (or ESP32 SoftAP Fallback) using HTTP REST (port `80`) and WebSocket (port `81`).

## 2. Discovery & Offline Fallback
- **mDNS Service:** `led-control.local` (`_http._tcp` port `80`, `_ws._tcp` port `81`).
- **Manual IP Fallback:** Both clients support direct IP entry (e.g., `192.168.x.x` on LAN, or `192.168.4.1` in SoftAP fallback) and persist the last-known address.
- **Access-Point Fallback:** If configured Wi-Fi fails after 3 attempts (12s timeout each) or is unconfigured, the ESP32 starts SoftAP `LED-Control-Setup` (WPA2-protected) while keeping the lighting engine and capacitive touch active.

## 3. REST Endpoints (`/api/v1/*`)
| Method | Endpoint | Auth | Description |
| :--- | :--- | :---: | :--- |
| `GET` | `/api/v1/device` | Public | Device identity, firmware version, pixel count, mDNS host |
| `GET` | `/api/v1/status` | Public | Full canonical device state snapshot + `revision` |
| `GET` | `/api/v1/modes` | Public | List of all 6 modes and sub-effect counts |
| `GET` | `/api/v1/effects` | Public | Active mode and sub-effect ID |
| `GET` | `/api/v1/config` | Public | Full configuration & calibration state (never exposes Wi-Fi password) |
| `POST` | `/api/v1/power` | Token* | `{ "power": boolean }` |
| `POST` | `/api/v1/brightness` | Token* | `{ "brightness": 0..255 }` (clamped by firmware ceiling) |
| `POST` | `/api/v1/mode` | Token* | `{ "mode": 1..6 }` |
| `POST` | `/api/v1/effect` | Token* | `{ "subEffectId": 1..N }` |
| `POST` | `/api/v1/theme` | Token* | `{ "themeId": 1..30 }` (switches to Mode 5 + theme) |
| `POST` | `/api/v1/music/config` | Token* | `{ "autoCycle", "cycleIntervalSec", "sensitivity", "noiseThreshold" }` |
| `POST` | `/api/v1/settings` | Token* | `{ "speed"?: 0..255, "color"?: { r, g, b } }` |
| `POST` | `/api/v1/provisioning` | Token* | `{ "ssid", "password", "localToken"? }` — stores in ESP32 NVS |
| `POST` | `/api/v1/provisioning/reset` | Token* | Clears NVS Wi-Fi credentials and enters SoftAP fallback |

*\*Token required (`Authorization: Bearer <token>` or `X-Device-Token: <token>`) once a local token is provisioned.*

## 4. WebSocket Protocol (`ws://<host>:81`, `protocolVersion: 1`)
- **`state_snapshot`**: Sent immediately when a client connects.
- **`state_update`**: Broadcast to all connected clients whenever `DeviceStateManager::revision` increments (from Mobile, Web, Capacitive Touch, or Wi-Fi state changes).

## 5. Multi-Client Synchronization & Conflict Policy
- The ESP32 is the single source of truth and assigns a monotonically increasing `revision` integer on every state change.
- Clients reject any incoming payload whose `revision` is older than their `lastRevision`, preventing stale HTTP responses from overwriting newer WebSocket updates (e.g., physical capacitive touch switches).

## 6. Local Trust Boundary
- Wi-Fi passwords and local tokens are stored in ESP32 NVS (`Preferences`) and are never returned in API responses or logged to Serial.
- Request bodies are bounded to `1024` bytes and validated before reaching `LightingEngine`.
