# Cloud Backend (`cloud/`)

> **Status:** Placeholder (Scheduled for **Phase 6: Cloud Backend & Anywhere Access**)

## Responsibility
- Remote relay / broker and REST/WebSocket API for controlling LED devices outside the local network.
- User authentication, device registration, and per-device authorization.
- Persistent device state, user presets, and telemetry/health status.

## Planned Structure
- `src/` — API routes, auth middleware, device gateway, and state persistence.
- `tests/` — Unit and API integration tests.
