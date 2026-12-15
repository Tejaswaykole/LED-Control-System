# 8-Phase Development Roadmap

This project follows a strict, gated 8-phase delivery plan. Work on a subsequent phase begins only after the current phase's deliverables are complete and verified.

---

## Phase 1: Project Foundation & Architecture *(Current)*
- **Objective:** Establish the repository as the single source of truth with clean architecture, documentation, security boundaries, and environment separation.
- **Deliverables:**
  - Git repository initialization with `.gitignore` and `.gitattributes`.
  - Modular directory layout (`app/`, `firmware/`, `cloud/`, `shared/`, `docs/`, `scripts/`).
  - `.env.example` template with zero real secrets.
  - Foundational docs: `README.md`, `ARCHITECTURE.md`, `ROADMAP.md`, `PROTOCOL.md`, `SECURITY.md`, `CONTRIBUTING.md`.
- **Exit Criteria:** Clean Git tree, all foundational docs reviewed, no premature feature code.

## Phase 2: UI/UX Design & Application Development
- **Objective:** Build the client application UI/UX and state management layer against mocked/local state before hardware/network binding.
- **Deliverables:** App scaffold in `app/`, responsive UI for power, brightness, color picker, and 6-mode selector, plus UI/state unit tests.

## Phase 3: ESP32 Firmware & Hardware Integration
- **Objective:** Set up ESP32 toolchain, NeoPixel strip driver, pin/power safety limits, and hardware smoke tests.
- **Deliverables:** Firmware scaffold in `firmware/`, HAL for WS2812B/SK6812, serial diagnostics, and hardware test harness.

## Phase 4: Lighting Engine & Six Lighting Modes
- **Objective:** Implement a non-blocking lighting engine on the ESP32 supporting six distinct lighting modes with smooth transitions.
- **Deliverables:** Lighting engine core + 6 modes (e.g., Solid, Breathe/Pulse, Rainbow Cycle, Chase/Comet, Twinkle/Sparkle, Fire/Wave — finalized in Phase 4) + unit/timing tests.

## Phase 5: Local Network Communication
- **Objective:** Enable low-latency LAN discovery and control between `app/` and `firmware/`.
- **Deliverables:** mDNS discovery, local HTTP REST + WebSocket server on ESP32, `LocalTransport` adapter in `app/`, and local auth/rate-limiting.

## Phase 6: Cloud Backend & Anywhere Access
- **Objective:** Enable secure remote control from outside the local network.
- **Deliverables:** Cloud API & WebSocket/MQTT relay in `cloud/`, user/device auth, ESP32 cloud client, and `CloudTransport` adapter in `app/`.

## Phase 7: Integration, Testing & Optimization
- **Objective:** End-to-end verification across app, firmware, and cloud under real-world network conditions.
- **Deliverables:** End-to-end test suite, latency/FPS profiling, memory/power optimization, and security audit.

## Phase 8: Final Release & Documentation
- **Objective:** Production hardening, release packaging, and complete user/developer documentation.
- **Deliverables:** Versioned release tags, flashing/deployment guides, troubleshooting docs, and final release checklist.
