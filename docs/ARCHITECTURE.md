# System Architecture — LED Control System

## 1. High-Level Topology

The LED Control System is designed around four decoupled layers that communicate through well-defined contracts in `shared/` and `docs/PROTOCOL.md`.

```text
+-------------------+         Local Network (Phase 5)         +-----------------------+
|                   |  <--- mDNS + HTTP / WebSocket (LAN) --> |                       |
|   Client App      |                                         |   ESP32 Firmware      |
|     (app/)        |                                         |     (firmware/)       |
|                   |         Cloud Anywhere (Phase 6)        |                       |
|                   |  <--- HTTPS / WSS ---> +-------------+  |  +-----------------+  |
+-------------------+                        | Cloud       |  |  | Lighting Engine |  |
                                             | Backend     |<-+->| (6 Modes, Ph.4) |  |
                                             | (cloud/)    |  |  +-----------------+  |
                                             +-------------+  |           |           |
                                                              |           v           |
                                                              |   NeoPixel Strip      |
                                                              |   (WS2812B / SK6812)  |
                                                              +-----------------------+
```

---

## 2. Module Responsibilities & Boundaries

### 2.1 Client Application (`app/`) — Phase 2
- **Owns:** User interface, color/brightness/mode controls, device list, preset management, and local/cloud transport selection.
- **Does NOT own:** LED frame rendering, hardware pin mappings, or cloud database credentials.
- **Clean Architecture:**
  - `UI / Presentation`: Screens, widgets, and design tokens.
  - `Domain / State`: Immutable LED state model, validation, and transport interface.
  - `Data / Transport`: Pluggable adapters (`LocalTransport` in Phase 5, `CloudTransport` in Phase 6).

### 2.2 ESP32 Firmware (`firmware/`) — Phases 3 & 4
- **Owns:** Wi-Fi connectivity, hardware driver abstraction (NeoPixel RMT/I2S), non-blocking frame loop, six lighting modes, and local/cloud command handling.
- **Does NOT own:** User account management or multi-device cloud orchestration.
- **Subsystems:**
  - `Hardware Abstraction Layer (HAL)`: Pin configuration, power/current safety limits, LED strip initialization (Phase 3).
  - `Lighting Engine`: Deterministic, non-blocking state machine rendering the 6 lighting modes at target FPS (Phase 4).
  - `Network Transport`: Local HTTP/WebSocket + mDNS (Phase 5) and outbound TLS/MQTT or WSS client (Phase 6).

### 2.3 Cloud Backend (`cloud/`) — Phase 6
- **Owns:** User authentication, device registry, authorization (which user can control which ESP32), real-time command relay, and last-known-state persistence.
- **Does NOT own:** Frame-by-frame LED animation math (animations always run locally on the ESP32 to avoid network jitter).

### 2.4 Shared Contracts (`shared/`) — Phase 1+
- **Owns:** Canonical JSON schemas, mode enums, parameter bounds (brightness `0–255`, speed `0–255`, RGB hex/tuple), and error codes.

---

## 3. Transport & State Synchronization Strategy

1. **Command-Driven State:** The ESP32 is the source of truth for live hardware state (`power`, `brightness`, `mode`, `color`, `speed`, `online`).
2. **Local-First Preference:** When the client app is on the same LAN as the ESP32, it prefers direct local WebSocket/HTTP communication for sub-50ms responsiveness.
3. **Cloud Fallback / Anywhere Access:** When away from the LAN, the client app routes identical command payloads through `cloud/`, which authenticates the user and forwards commands over an encrypted persistent connection to the ESP32.
4. **Idempotent Payloads:** Commands use the same schema across both transports so neither the UI nor the lighting engine needs transport-specific logic.

---

## 4. Security Boundaries

- **Untrusted Inputs:** All incoming payloads (LAN or Cloud) are validated against schema bounds before reaching the lighting engine.
- **Secret Isolation:** Wi-Fi credentials, local API tokens, JWT secrets, and TLS/MQTT credentials are never committed to Git.
- **Least Privilege:** Devices authenticate to the cloud with per-device tokens/certificates; compromise of one device does not grant access to other devices.
