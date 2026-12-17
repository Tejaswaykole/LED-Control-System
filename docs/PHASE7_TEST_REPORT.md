# Phase 7 — System Test Report & Acceptance Matrix

> **Honesty Policy:** Automated software/contract tests below were executed in this environment. Physical ESP32 hardware tests and live deployed Supabase/MQTT broker tests are marked **NOT TESTED** until physical bench verification is performed.

| Test ID | Component | Description | Status | Evidence |
| :--- | :--- | :--- | :--- | :--- |
| `T7-01` | Shared Domain | 6 modes + aligned sub-effect counts (`8/10/10/4/30/4`) & 92px calibration | **PASS** | `app/web/src/domain.test.ts` |
| `T7-02` | Web UI & React Bits | 6-mode render, touch simulation, navigation across 4 tabs | **PASS** | `app/web/src/App.test.tsx` |
| `T7-03` | Local Transport | REST `/api/v1/*`, auth headers, WS snapshot/update, stale revision guard | **PASS** | `app/web/src/localTransport.test.ts` |
| `T7-04` | Cloud & Hybrid | Owner login, command ack, local-first fallback to cloud without duplicates | **PASS** | `app/web/src/cloudTransport.test.ts` |
| `T7-05` | Cloud Gateway | Single-owner auth, pairing lockout/expiry/revocation, MQTT ACLs, RLS SQL | **PASS** | `cloud/tests/test_cloud_backend.py` |
| `T7-06` | Web Production Build | `tsc --noEmit && vite build` | **PASS** | `app/web/dist/` |
| `T7-07` | ESP32 Firmware Compile | `pio run -e esp32doit-devkit-v1` | **IN PROGRESS / PENDING** | `task-312` toolchain download |
| `T7-08` | Physical Bench (Stages 1–6) | Electrical check, 92px strip, KY-037, Touch, LAN/AP, live Cloud | **NOT TESTED** | Requires physical hardware |
