# Cloud Architecture, Security & Anywhere Access (Phase 6)

## 1. Selected Services & Reasoning
- **Supabase Auth + PostgreSQL + RLS:** Provides proven JWT owner authentication, relational persistence, and database-enforced Row Level Security (`auth.uid() = owner_id`) with a single-owner trigger (`enforce_single_owner`) preventing arbitrary public signups after owner enrollment.
- **Dedicated Cloud Gateway (`cloud/src/`) + MQTT over TLS (`8883`):** Supabase Realtime is not a constrained-device IoT transport. An outbound MQTT-over-TLS connection from the ESP32 avoids router port forwarding, supports TLS CA verification, and enforces per-device topic ACLs (`led-control/{deviceId}/commands|state|events|ack`).

## 2. Hybrid Local-First Architecture
- **Local Priority:** Mobile and Web apps probe/use `LocalTransport` (Phase 5) when on the same LAN.
- **Cloud Fallback:** When off-LAN, clients route identical command schemas through `CloudTransport` -> Cloud Gateway (HTTPS/WSS) -> MQTT over TLS -> ESP32.
- **Offline Independence:** If internet or cloud is down, the ESP32 continues running `LightingEngine`, capacitive touch, and the Phase 5 LAN API with zero reboots.

## 3. Pairing & Device Credential Lifecycle
1. Owner signs in and calls `POST /api/cloud/v1/pairing/start` -> generates a short-lived, 6-character pairing code (stored hashed, max 5 attempts, 5-minute TTL).
2. ESP32 enters authorized pairing mode; owner confirms via `POST /api/cloud/v1/pairing/confirm`.
3. Gateway issues a unique per-device credential (hash stored in `device_credentials`), invalidates the pairing code, and provisions the ESP32.
4. Compromised devices can be revoked immediately (`POST /api/cloud/v1/devices/{id}/revoke`), and physical re-pairing clears NVS credentials via `POST /api/v1/provisioning/reset` or long-press recovery.

## 4. Command Lifecycle & Desired/Reported State
`CREATED -> AUTHORIZED -> PUBLISHED -> RECEIVED -> APPLIED -> ACKNOWLEDGED` (or `REJECTED` / `EXPIRED` / `FAILED` / `OFFLINE`).
- Commands carry a `commandId` (idempotency) and `expiresAt` TTL so stale commands never replay after device reconnection.
- The ESP32 is the authority for `reported_state` (`reported_revision`); offline devices never display unconfirmed `desired_state` as hardware reality.
