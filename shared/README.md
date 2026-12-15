# Shared Contracts & Schemas (`shared/`)

> **Status:** Placeholder (Defined in **Phase 1**, implemented across **Phases 2–6**)

## Responsibility
- Single source of truth for data models, command schemas, lighting mode identifiers, and error codes shared across `app/`, `firmware/`, and `cloud/`.
- Ensures protocol compatibility between local network and cloud transports.

## Planned Structure
- `schemas/` — JSON Schemas / protocol definitions for device state, commands, and lighting mode parameters.
