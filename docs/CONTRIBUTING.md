# Contributing & Git Workflow

This repository is the **single source of truth** for the LED Control System.

## 1. Branching Strategy
- `main`: Always stable, clean, and reflects completed, verified phase milestones.
- Feature / Phase branches:
  - `phase-2/ui-scaffold`
  - `phase-3/esp32-hal`
  - `phase-4/lighting-engine`
  - `fix/<short-description>`

## 2. Commit Conventions (Conventional Commits)
Use clear, atomic commits formatted as:
- `feat(app): ...` — New feature in a module
- `feat(firmware): ...` — Firmware feature
- `docs(arch): ...` — Documentation updates
- `chore(repo): ...` — Tooling, `.gitignore`, project setup
- `fix(cloud): ...` — Bug fixes

## 3. Code Quality & Review Standards
- Keep modules decoupled (`app/`, `firmware/`, `cloud/`, `shared/`).
- Do not mix phase work; stay within the active phase's scope.
- Ensure no `.env`, credentials, or build artifacts are staged before committing (`git status` / `git diff --cached`).
- Document any new environment variables in `.env.example`.
