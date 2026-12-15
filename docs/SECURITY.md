# Security & Environment Separation Policy

## 1. Secret Management
- **Never commit secrets** (Wi-Fi passwords, API keys, JWT secrets, TLS private keys, MQTT passwords, or device tokens) to Git.
- Always use `.env` (gitignored) for local development and `.env.example` (tracked) to document required variables with safe placeholder values.
- For ESP32 firmware, sensitive build-time or provisioning values must live in gitignored `secrets.h` / local `.env` or be provisioned at runtime via secure onboarding (Phase 3/5/6).

## 2. Environment Separation
- Maintain distinct configurations for `development`, `staging`, and `production`.
- Never reuse development tokens or weak placeholder secrets in production.

## 3. Network & API Security (Phases 5 & 6)
- **Local Network (Phase 5):** Authenticate state-mutating requests with a shared local token or pairing secret; validate and bound-check all JSON inputs before passing to the lighting engine.
- **Cloud Backend (Phase 6):**
  - Enforce TLS (`https://`, `wss://`, `mqtts://`) for all external traffic.
  - Authenticate users (e.g., short-lived JWTs) and devices (per-device credentials/certificates).
  - Enforce strict ownership checks so a user can only read/control their own paired devices.

## 4. Hardware Safety (Phase 3)
- Enforce configurable maximum current/brightness limits in firmware to protect ESP32 regulators, USB ports, and NeoPixel strips from overcurrent.
