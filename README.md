# LED Control System

A local-first, dual-transport (Local LAN + ESP32 AP Fallback + Secure Cloud Anywhere Access) **ESP32-based LED Control System** driving a **92-pixel square perimeter** LED installation with **KY-037** music reactivity, **capacitive touch** mode switching, and separate **Mobile** and **Web** applications sharing a unified API contract.

> **Current Status:** **Phase 1 — Project Foundation & Architecture** (Audit & Alignment Complete)  
> This GitHub repository is the single source of truth for the entire project across all 8 controlled phases.

---

## Project Overview

### Key Capabilities (Planned Across Phases 2–6)
- **Six Lighting Modes (Phase 4):**
  1. **RGB Effects**
  2. **Decorative Indoor Light Shows**
  3. **Ten Game-Inspired Animations**
  4. **Twinkle Stars**
  5. **Thirty Ambient Color Themes**
  6. **KY-037 Music Reactive Mode** (supports both **automatic cycling** and **manual effect selection**)
- **92-Pixel Square Perimeter & Calibration:** Spatial effects map to a 92-pixel square perimeter with user-calibratable corner/direction/offset alignment.
- **Capacitive Touch Switching:** Physical touch input on the ESP32 switches modes offline and syncs state back to connected apps.
- **Local-First, Offline & AP Fallback (Phase 5):** Direct LAN control without internet, plus automatic ESP32 Access-Point (SoftAP) fallback for offline control and Wi-Fi provisioning.
- **Secure Remote Access from Anywhere (Phase 6):** Encrypted cloud relay for off-LAN control.
- **Separate Mobile & Web Apps (Phase 2):** Distinct Mobile (on-the-go, LAN/AP onboarding) and Web (dashboard, perimeter calibration, full theme/animation browsing) experiences consuming shared API contracts (`docs/PROTOCOL.md`).

> **Hardware Note:** The ESP32 controller, 92-pixel square perimeter layout, KY-037 sound sensor, and capacitive touch input are confirmed. The exact LED chipset, operating voltage, color order, and GPIO pinout are **unverified** and will be confirmed on physical hardware in **Phase 3**.

---

## Repository Structure

```text
.
├── .env.example          # Environment variable template (no real secrets)
├── .gitattributes        # Cross-platform line-ending normalization
├── .gitignore            # Strict exclusion of secrets, build artifacts, and caches
├── README.md             # Project overview and navigation
├── docs/                 # Foundational architecture, roadmap, protocol, security, and Git guides
│   ├── ARCHITECTURE.md   # System topology, Mobile/Web split, hardware status, and security
│   ├── CONTRIBUTING.md   # Git workflow, commit conventions, and review standards
│   ├── PROTOCOL.md       # Unified state/command contract, 6 modes, and calibration schema
│   ├── ROADMAP.md        # 8-phase controlled development plan & measurable exit criteria
│   └── SECURITY.md       # Secret management, SoftAP/LAN/Cloud auth, and safety baseline
├── app/                  # Mobile & Web client applications (Phase 2)
├── firmware/             # ESP32 hardware integration & 6-mode lighting engine (Phases 3–4)
├── cloud/                # Cloud backend & anywhere access (Phase 6)
├── shared/               # Shared schemas & protocol definitions
└── scripts/              # Build, lint, and validation scripts
```

---

## 8-Phase Development Roadmap

| Phase | Name | Status |
| :---: | :--- | :--- |
| **1** | Project Foundation & Architecture | **Complete** |
| **2** | UI/UX Design & Application Development | **Complete** |
| **3** | ESP32 Firmware & Hardware Integration | **Complete (Software/HAL; Physical Pending)** |
| **4** | Lighting Engine & Six Lighting Modes | **Complete (Software; Physical Pending)** |
| **5** | Local Network Communication | **Complete (Software; Physical Pending)** |
| **6** | Cloud Backend & Anywhere Access | **Complete (Gateway/Client; Live Deploy Pending)** |
| **7** | Integration, Testing & Optimization | **Complete (Automated Verified; Physical Pending)** |
| **8** | Final Release & Documentation | Pending |

See [docs/ROADMAP.md](docs/ROADMAP.md) for detailed deliverables and measurable Phase 1 exit criteria.

---

## Documentation Index

- **System Architecture:** [docs/ARCHITECTURE.md](docs/ARCHITECTURE.md)
- **8-Phase Roadmap:** [docs/ROADMAP.md](docs/ROADMAP.md)
- **Protocol & State Contract:** [docs/PROTOCOL.md](docs/PROTOCOL.md)
- **Security & Environment Separation:** [docs/SECURITY.md](docs/SECURITY.md)
- **Contributing & Git Best Practices:** [docs/CONTRIBUTING.md](docs/CONTRIBUTING.md)
