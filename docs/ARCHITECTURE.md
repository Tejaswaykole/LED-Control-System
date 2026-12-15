# System Architecture — LED Control System

## 1. High-Level Topology

The LED Control System is a local-first, dual-transport ESP32-based lighting platform with physical capacitive touch control, KY-037 audio reactivity, a 92-pixel square perimeter LED layout, separate Mobile and Web client applications, and an optional cloud relay for anywhere access.

```text
+-----------------------+
|   Mobile App (app/)   | --+
|  (LAN, AP, Cloud)     |   |   Local-First (Phase 5)
+-----------------------+   +--> mDNS + HTTP / WebSocket (LAN) --+
                            |    or ESP32 SoftAP Fallback        |
+-----------------------+   |                                    v
|    Web App (app/)     | --+                          +--------------------+
| (Calibration, Shows)  |                              |   ESP32 Firmware   |
+-----------------------+   +--> HTTPS / WSS ---> +---------+  |   (firmware/)      |
                            |    (Phase 6)        | Cloud   |  |                    |
                            +-------------------> | Backend |<>| - Lighting Engine  |
                                                  | (cloud/)|  |   (6 Modes, Ph.4)  |
                                                  +---------+  | - 92px Perimeter   |
                                                               |   Mapping & Calib. |
                                                               | - Cap. Touch Input |
                                                               | - KY-037 Audio In  |
                                                               +--------------------+
                                                                         |
                                                                         v
                                                               92-Pixel Square Strip
                                                               (Chipset/Voltage TBD)
```

---

## 2. Module Responsibilities & Boundaries

### 2.1 Client Applications (`app/`) — Phase 2
Mobile and Web applications have distinct UX responsibilities while consuming the **exact same shared API contracts** (`docs/PROTOCOL.md` and `shared/`):

- **Mobile Application (Planned: `app/mobile/`)**
  - **Owns:** On-the-go control, local LAN discovery (mDNS), offline control, ESP32 Access-Point (AP) fallback onboarding & Wi-Fi provisioning, quick mode/brightness/theme switching, and secure remote cloud control.
- **Web Application (Planned: `app/web/`)**
  - **Owns:** Desktop/browser dashboard, visual **92-pixel square perimeter mapping calibration** tool, full-catalog browsing for the **30 Ambient Color Themes** and **10 Game-Inspired Animations**, music-reactive sensitivity/auto-cycle controls, and device diagnostics.
- **Shared Application Architecture Rules:**
  - Both clients use a layered separation: `UI / Presentation` -> `Domain / State` -> `Data / Transport` (`LocalTransport` in Phase 5, `CloudTransport` in Phase 6).
  - Neither client performs LED frame rendering or stores hardware pin mappings.

### 2.2 ESP32 Firmware (`firmware/`) — Phases 3 & 4
- **Owns:** Hardware abstraction, 92-pixel perimeter mapping, non-blocking 6-mode lighting engine, KY-037 audio sampling, capacitive touch mode switching, Wi-Fi station + AP fallback, and local/cloud command handling.
- **Subsystems:**
  - `Hardware Abstraction Layer (HAL)` (Phase 3): LED driver (chipset & voltage verified in Phase 3), KY-037 sensor input, capacitive touch sensor input, and power/current safety limits.
  - `Perimeter Mapping & Calibration` (Phase 3–4): Maps logical 2D/edge coordinates onto the physical **92-pixel square perimeter** (start corner, direction, edge lengths/offsets).
  - `Lighting Engine` (Phase 4): Deterministic, non-blocking engine rendering the **6 lighting modes**, including **KY-037 Music Reactive** auto-cycling and manual sub-effect selection.
  - `Connectivity & Fallback` (Phases 5–6): Local HTTP/WebSocket + mDNS (Phase 5), **ESP32 SoftAP fallback** when Wi-Fi is unavailable/unconfigured, and outbound TLS/WSS/MQTT cloud client (Phase 6).

### 2.3 Cloud Backend (`cloud/`) — Phase 6
- **Owns:** User authentication, device registry, ownership authorization, encrypted command relay for anywhere access, and last-known-state persistence.
- **Does NOT own:** Real-time LED frame math (animations always execute locally on the ESP32 to prevent network jitter).

### 2.4 Shared Contracts (`shared/`) — Phase 1+
- **Owns:** Canonical JSON schemas, mode IDs (`1–6`), sub-effect/theme identifiers, calibration payload schema, parameter bounds, and error codes shared across Mobile, Web, Firmware, and Cloud.

---

## 3. Connectivity, Offline Operation & Fallback Strategy

1. **Local-First Operation:** When on the same Wi-Fi network, Mobile and Web clients communicate directly with the ESP32 over LAN HTTP/WebSocket for low-latency control.
2. **Offline Control:** The system operates fully without internet access. Both LAN clients and physical **capacitive touch mode switching** work offline.
3. **ESP32 Access-Point (AP) Fallback:** If stored Wi-Fi credentials are missing or unreachable, the ESP32 automatically activates a secured SoftAP fallback so users can connect directly for offline control and Wi-Fi provisioning.
4. **Secure Remote Access from Anywhere:** When outside the LAN, clients route identical contract payloads through `cloud/` over TLS to the ESP32's authenticated outbound connection.
5. **Physical Input Synchronization:** Mode changes triggered via **capacitive touch** update the ESP32's canonical state and broadcast to any connected LAN or Cloud clients.

---

## 4. Confirmed Hardware vs. Pending Verification

| Component / Parameter | Status | Details |
| :--- | :--- | :--- |
| Microcontroller | **Confirmed** | ESP32 |
| LED Layout | **Confirmed** | 92-pixel addressable strip in a **square perimeter** |
| Audio Sensor | **Confirmed** | **KY-037** sound/microphone module (Mode 6) |
| Physical Input | **Confirmed** | **Capacitive touch** input for mode switching |
| LED Chipset & Voltage | **Unverified (Phase 3)** | Exact IC (e.g., WS2812B vs SK6812 vs WS2811), supply voltage (e.g., 5V vs 12V), and color order must be verified before wiring |
| GPIO Pinout & Power Budget | **Unverified (Phase 3)** | Data pin, KY-037 pin(s), touch pin, logic level shifter, and PSU amperage to be verified in Phase 3 |
| Perimeter Corner Mapping | **Unverified (Phase 3–4)** | Starting corner index, CW/CCW direction, and edge pixel counts to be calibrated on physical frame |

---

## 5. Security Boundaries

- **Untrusted Inputs:** All LAN, SoftAP, and Cloud payloads are validated against schema bounds before reaching the lighting engine.
- **Secret Isolation:** Wi-Fi credentials, SoftAP passwords, local API tokens, JWT secrets, and cloud credentials are never committed to Git.
- **Least Privilege:** Per-device credentials for cloud access; compromised device credentials cannot access other users' devices.
