# 8-Phase Development Roadmap

This project follows a strict, gated 8-phase delivery plan. Work on a subsequent phase begins only after the current phase's exit criteria are verified.

---

## Phase 1: Project Foundation & Architecture *(Current)*
- **Objective:** Establish the GitHub repository as the single source of truth with clean architecture, aligned documentation, security boundaries, and environment separation.
- **Deliverables:**
  - Git repository initialized with `.gitignore` and `.gitattributes`.
  - Modular directory layout (`app/`, `firmware/`, `cloud/`, `shared/`, `docs/`, `scripts/`).
  - `.env.example` template with zero real secrets and no assumed hardware chipset/voltage.
  - Aligned foundational docs: `README.md`, `ARCHITECTURE.md`, `ROADMAP.md`, `PROTOCOL.md`, `SECURITY.md`, `CONTRIBUTING.md`.
- **Measurable Exit Criteria:**
  1. All 6 foundational docs (`README.md`, `ROADMAP.md`, `ARCHITECTURE.md`, `PROTOCOL.md`, `SECURITY.md`, `CONTRIBUTING.md`) and `.env.example` exist and are mutually consistent.
  2. All 6 lighting modes match the exact specification (RGB Effects, Decorative Indoor Light Shows, Ten Game-Inspired Animations, Twinkle Stars, Thirty Ambient Color Themes, KY-037 Music Reactive Mode).
  3. Music-reactive automatic cycling + manual selection, 92-pixel square perimeter calibration, capacitive touch switching, local-first/offline/AP fallback, and separate Mobile vs. Web responsibilities are explicitly documented.
  4. Confirmed hardware specs are separated from unverified specs (no assumed LED chipset or voltage).
  5. Zero hardcoded secrets or premature feature code (no UI screens, lighting effects, firmware, or cloud services) exist in the repository.
  6. Working tree is clean (`git status`) and committed to `main`.

## Phase 2: UI/UX Design & Application Development
- **Objective:** Design and build separate Mobile and Web application scaffolds and state management layers in `app/` against mocked state using the shared API contract.
- **Deliverables:** Mobile UI (quick control, LAN/AP onboarding), Web UI (dashboard, 92-pixel perimeter calibration UI, 30 themes & 10 game animations browser), shared domain/state layer, and UI/state unit tests.

## Phase 3: ESP32 Firmware & Hardware Integration
- **Objective:** Verify physical hardware specifications (LED chipset, voltage, color order, PSU current, GPIO pins) and implement the ESP32 HAL.
- **Deliverables:** Hardware verification log, firmware scaffold in `firmware/`, verified LED driver, KY-037 audio input driver, capacitive touch driver, 92-pixel perimeter calibration storage, and hardware smoke tests.

## Phase 4: Lighting Engine & Six Lighting Modes
- **Objective:** Implement a non-blocking lighting engine on the ESP32 supporting all six modes and 92-pixel perimeter mapping.
- **Deliverables:**
  - Mode 1: RGB Effects
  - Mode 2: Decorative Indoor Light Shows
  - Mode 3: Ten Game-Inspired Animations
  - Mode 4: Twinkle Stars
  - Mode 5: Thirty Ambient Color Themes
  - Mode 6: KY-037 Music Reactive Mode (automatic cycling + manual effect selection)
  - Capacitive touch mode switching integration and frame-timing tests.

## Phase 5: Local Network Communication
- **Objective:** Enable local-first, offline-capable LAN control and ESP32 Access-Point (AP) fallback.
- **Deliverables:** mDNS discovery, local HTTP REST + WebSocket server on ESP32, secured SoftAP fallback + Wi-Fi provisioning, `LocalTransport` adapter for Mobile/Web, and local input validation/auth.

## Phase 6: Cloud Backend & Anywhere Access
- **Objective:** Enable secure remote control from anywhere outside the local network.
- **Deliverables:** Cloud API & TLS/WSS/MQTT relay in `cloud/`, user/device authentication, ESP32 cloud client, and `CloudTransport` adapter for Mobile/Web.

## Phase 7: Integration, Testing & Optimization
- **Objective:** End-to-end verification across Mobile, Web, ESP32 firmware, physical sensors, and Cloud under real-world network conditions.
- **Deliverables:** End-to-end test suite, FPS/latency profiling, memory/power optimization, AP fallback stress tests, and security audit.

## Phase 8: Final Release & Documentation
- **Objective:** Production hardening, release packaging, and complete user/developer documentation.
- **Deliverables:** Versioned release tags, flashing/deployment guides, calibration & wiring documentation, and final release checklist.
