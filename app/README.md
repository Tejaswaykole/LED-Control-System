# Client Applications (`app/`)

> **Status:** Placeholder (Scheduled for **Phase 2: UI/UX Design & Application Development**)

## Responsibility
Provides separate **Mobile** and **Web** user experiences while sharing a single canonical API & state contract (`docs/PROTOCOL.md` and `shared/`):

- **Mobile Application (Planned: `app/mobile/`)**
  - On-the-go control of power, brightness, and all 6 lighting modes.
  - Local LAN discovery (mDNS), offline control, and **ESP32 SoftAP fallback** onboarding / Wi-Fi provisioning.
  - Secure remote control via Cloud Backend (Phase 6).
- **Web Application (Planned: `app/web/`)**
  - Desktop/browser dashboard for rich configuration and monitoring.
  - Interactive **92-pixel square perimeter** mapping & calibration UI.
  - Full browsing/tuning for the **30 Ambient Color Themes**, **10 Game-Inspired Animations**, and **KY-037 Music Reactive** auto-cycle/manual selection settings.

## Planned Structure
- `src/` — Shared domain/state models, transport interfaces, and platform modules (`mobile/`, `web/` in Phase 2).
- `assets/` — Icons, fonts, and visual assets.
- `tests/` — Unit, widget/component, and integration tests.
