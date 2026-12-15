# LED Control System

A modular, dual-transport (Local Network + Cloud Anywhere Access) NeoPixel LED Control System built on ESP32 hardware, a dedicated client application, and a cloud relay backend.

> **Current Status:** **Phase 1 — Project Foundation & Architecture** (Complete / Active Baseline)  
> This repository is the single source of truth for the entire project across all 8 controlled phases.

---

## Project Overview

The LED Control System enables reliable, low-latency control of addressable NeoPixel LED strips (WS2812B / SK6812) both on the local Wi-Fi network and remotely from anywhere via the cloud.

### Core Architectural Principles
- **Clean Architecture & Modularity:** Strict separation between UI (`app/`), embedded hardware & lighting engine (`firmware/`), cloud relay (`cloud/`), and shared protocol contracts (`shared/`).
- **Transport Agnostic Control:** The client app and lighting engine communicate through a unified state/command schema (`docs/PROTOCOL.md`), allowing seamless switching between Local Network (Phase 5) and Cloud Backend (Phase 6).
- **Security & Secret Separation:** Zero hardcoded credentials. All secrets and environment-specific values live in untracked `.env` / local config files modeled after `.env.example`.
- **Controlled Phased Delivery:** Each phase has explicit entry/exit criteria and is verified before advancing.

---

## Repository Structure

```text
.
├── .env.example          # Environment variable template (no real secrets)
├── .gitattributes        # Cross-platform line-ending normalization
├── .gitignore            # Strict exclusion of secrets, build artifacts, and caches
├── README.md             # Project overview and navigation
├── docs/                 # Foundational architecture, roadmap, protocol, security, and Git guides
│   ├── ARCHITECTURE.md   # System topology, module boundaries, and data flows
│   ├── CONTRIBUTING.md   # Git workflow, commit conventions, and review standards
│   ├── PROTOCOL.md       # Unified state/command contract specification
│   ├── ROADMAP.md        # 8-phase controlled development plan
│   └── SECURITY.md       # Secret management, auth, and network security baseline
├── app/                  # Client application (Phase 2)
├── firmware/             # ESP32 hardware integration & 6-mode lighting engine (Phases 3–4)
├── cloud/                # Cloud backend & anywhere access (Phase 6)
├── shared/               # Shared schemas & protocol definitions
└── scripts/              # Build, lint, and validation scripts
```

---

## 8-Phase Development Roadmap

| Phase | Name | Status |
| :---: | :--- | :--- |
| **1** | Project Foundation & Architecture | **In Progress / Baseline** |
| **2** | UI/UX Design & Application Development | Pending |
| **3** | ESP32 Firmware & Hardware Integration | Pending |
| **4** | Lighting Engine & Six Lighting Modes | Pending |
| **5** | Local Network Communication | Pending |
| **6** | Cloud Backend & Anywhere Access | Pending |
| **7** | Integration, Testing & Optimization | Pending |
| **8** | Final Release & Documentation | Pending |

See [docs/ROADMAP.md](docs/ROADMAP.md) for detailed deliverables and exit criteria for every phase.

---

## Documentation Index

- **System Architecture:** [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md)
- **8-Phase Roadmap:** [docs/ROADMAP.md](docs/ROADMAP.md)
- **Protocol & State Contract:** [docs/PROTOCOL.md](docs/PROTOCOL.md)
- **Security & Environment Separation:** [docs/SECURITY.md](docs/SECURITY.md)
- **Contributing & Git Best Practices:** [docs/CONTRIBUTING.md](docs/CONTRIBUTING.md)

---

## Getting Started (Phase 1)

1. Copy `.env.example` to `.env` for local development (never commit `.env`).
2. Review [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md) and [docs/ROADMAP.md](docs/ROADMAP.md) before starting Phase 2.
