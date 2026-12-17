# Cloud Backend (`cloud/`)

> **Phase 6:** Cloud Gateway (FastAPI + WebSocket + MQTT over TLS Bridge) & Supabase PostgreSQL/RLS migrations.

## Modules
- `supabase/migrations/0001_initial_schema.sql` — PostgreSQL tables, single-owner trigger, and Row Level Security policies.
- `src/config.py` — Environment-separated settings (`cloud/.env.example`).
- `src/auth.py` — Single-owner JWT auth, password hashing, and per-device credential hashing/revocation.
- `src/pairing.py` — Short-lived, attempt-limited device pairing and claim flow.
- `src/commands.py` — Idempotent command lifecycle (`CREATED -> ... -> ACKNOWLEDGED | EXPIRED | OFFLINE`).
- `src/state_sync.py` — Desired-state vs. reported-state reconciliation and presence tracking.
- `src/mqtt_bridge.py` — Topic-restricted MQTT over TLS bridge (`led-control/{deviceId}/...`).
- `src/main.py` — FastAPI HTTPS/REST + WebSocket gateway.
