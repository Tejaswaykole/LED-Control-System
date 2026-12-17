-- ============================================================================
-- LED Control System - Supabase PostgreSQL Schema & Row Level Security (Phase 6)
-- Single-Owner Personal IoT Architecture
-- ============================================================================

CREATE EXTENSION IF NOT EXISTS "pgcrypto";

-- 1. Owner Profiles (Single-Owner Enforcement)
CREATE TABLE IF NOT EXISTS owner_profiles (
  id UUID PRIMARY KEY REFERENCES auth.users(id) ON DELETE CASCADE,
  email TEXT NOT NULL UNIQUE,
  display_name TEXT NOT NULL DEFAULT 'Owner',
  created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);

-- Enforce single-owner enrollment at database level
CREATE OR REPLACE FUNCTION enforce_single_owner()
RETURNS TRIGGER AS $$
BEGIN
  IF (SELECT COUNT(*) FROM owner_profiles) >= 1 THEN
    RAISE EXCEPTION 'Single-owner constraint: an owner profile already exists.';
  END IF;
  RETURN NEW;
END;
$$ LANGUAGE plpgsql;

DROP TRIGGER IF EXISTS trg_single_owner ON owner_profiles;
CREATE TRIGGER trg_single_owner
  BEFORE INSERT ON owner_profiles
  FOR EACH ROW EXECUTE FUNCTION enforce_single_owner();

-- 2. Devices
CREATE TABLE IF NOT EXISTS devices (
  id TEXT PRIMARY KEY,
  owner_id UUID NOT NULL REFERENCES owner_profiles(id) ON DELETE CASCADE,
  name TEXT NOT NULL DEFAULT '92px Perimeter LED',
  firmware_version TEXT NOT NULL DEFAULT '0.3.0-phase3',
  online BOOLEAN NOT NULL DEFAULT false,
  mqtt_connected BOOLEAN NOT NULL DEFAULT false,
  last_seen_at TIMESTAMPTZ,
  created_at TIMESTAMPTZ NOT NULL DEFAULT now(),
  updated_at TIMESTAMPTZ NOT NULL DEFAULT now()
);

CREATE INDEX IF NOT EXISTS idx_devices_owner_id ON devices(owner_id);

-- 3. Device Credentials (Server-side only; never exposed to client queries)
CREATE TABLE IF NOT EXISTS device_credentials (
  id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
  device_id TEXT NOT NULL REFERENCES devices(id) ON DELETE CASCADE,
  token_hash TEXT NOT NULL,
  revoked BOOLEAN NOT NULL DEFAULT false,
  created_at TIMESTAMPTZ NOT NULL DEFAULT now(),
  revoked_at TIMESTAMPTZ
);

CREATE INDEX IF NOT EXISTS idx_device_creds_device_id ON device_credentials(device_id);

-- 4. Pairing Sessions (Short-lived, attempt-limited)
CREATE TABLE IF NOT EXISTS pairing_sessions (
  id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
  owner_id UUID NOT NULL REFERENCES owner_profiles(id) ON DELETE CASCADE,
  device_id TEXT NOT NULL,
  pairing_code_hash TEXT NOT NULL,
  attempts INTEGER NOT NULL DEFAULT 0,
  max_attempts INTEGER NOT NULL DEFAULT 5,
  used BOOLEAN NOT NULL DEFAULT false,
  expires_at TIMESTAMPTZ NOT NULL,
  created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);

-- 5. Device State (Desired vs Reported)
CREATE TABLE IF NOT EXISTS device_state (
  device_id TEXT PRIMARY KEY REFERENCES devices(id) ON DELETE CASCADE,
  desired_state JSONB NOT NULL DEFAULT '{}'::jsonb,
  reported_state JSONB NOT NULL DEFAULT '{}'::jsonb,
  reported_revision BIGINT NOT NULL DEFAULT 0,
  updated_at TIMESTAMPTZ NOT NULL DEFAULT now()
);

-- 6. Device Settings (Persisted calibration & preferences)
CREATE TABLE IF NOT EXISTS device_settings (
  device_id TEXT PRIMARY KEY REFERENCES devices(id) ON DELETE CASCADE,
  calibration JSONB NOT NULL DEFAULT '{}'::jsonb,
  music_config JSONB NOT NULL DEFAULT '{}'::jsonb,
  updated_at TIMESTAMPTZ NOT NULL DEFAULT now()
);

-- 7. Device Commands (Lifecycle Tracking)
CREATE TABLE IF NOT EXISTS device_commands (
  id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
  device_id TEXT NOT NULL REFERENCES devices(id) ON DELETE CASCADE,
  owner_id UUID NOT NULL REFERENCES owner_profiles(id) ON DELETE CASCADE,
  command_type TEXT NOT NULL,
  payload JSONB NOT NULL,
  status TEXT NOT NULL CHECK (
    status IN (
      'CREATED', 'AUTHORIZED', 'PUBLISHED', 'RECEIVED',
      'APPLIED', 'ACKNOWLEDGED', 'REJECTED', 'EXPIRED', 'FAILED', 'OFFLINE'
    )
  ),
  error_message TEXT,
  created_at TIMESTAMPTZ NOT NULL DEFAULT now(),
  expires_at TIMESTAMPTZ NOT NULL,
  acknowledged_at TIMESTAMPTZ
);

CREATE INDEX IF NOT EXISTS idx_device_commands_device_created
  ON device_commands(device_id, created_at DESC);

-- 8. Device Events (Presence, Touch, Reconnects, Failures)
CREATE TABLE IF NOT EXISTS device_events (
  id UUID PRIMARY KEY DEFAULT gen_random_uuid(),
  device_id TEXT NOT NULL REFERENCES devices(id) ON DELETE CASCADE,
  event_type TEXT NOT NULL,
  metadata JSONB NOT NULL DEFAULT '{}'::jsonb,
  created_at TIMESTAMPTZ NOT NULL DEFAULT now()
);

-- ============================================================================
-- ROW LEVEL SECURITY (RLS) POLICIES
-- ============================================================================

ALTER TABLE owner_profiles ENABLE ROW LEVEL SECURITY;
ALTER TABLE devices ENABLE ROW LEVEL SECURITY;
ALTER TABLE device_credentials ENABLE ROW LEVEL SECURITY;
ALTER TABLE pairing_sessions ENABLE ROW LEVEL SECURITY;
ALTER TABLE device_state ENABLE ROW LEVEL SECURITY;
ALTER TABLE device_settings ENABLE ROW LEVEL SECURITY;
ALTER TABLE device_commands ENABLE ROW LEVEL SECURITY;
ALTER TABLE device_events ENABLE ROW LEVEL SECURITY;

-- Owner Profiles: only the owner can read/update their own profile
CREATE POLICY owner_select_self ON owner_profiles
  FOR SELECT USING (auth.uid() = id);
CREATE POLICY owner_update_self ON owner_profiles
  FOR UPDATE USING (auth.uid() = id);

-- Devices: owner isolation
CREATE POLICY devices_owner_all ON devices
  FOR ALL USING (auth.uid() = owner_id) WITH CHECK (auth.uid() = owner_id);

-- Device Credentials: NO direct client access (service-role backend only)
CREATE POLICY device_credentials_deny_all ON device_credentials
  FOR ALL USING (false);

-- Pairing Sessions: owner can read/create their own pairing sessions
CREATE POLICY pairing_owner_all ON pairing_sessions
  FOR ALL USING (auth.uid() = owner_id) WITH CHECK (auth.uid() = owner_id);

-- Device State & Settings: owner access via device ownership
CREATE POLICY device_state_owner_select ON device_state
  FOR SELECT USING (
    EXISTS (SELECT 1 FROM devices d WHERE d.id = device_state.device_id AND d.owner_id = auth.uid())
  );
CREATE POLICY device_state_owner_update ON device_state
  FOR UPDATE USING (
    EXISTS (SELECT 1 FROM devices d WHERE d.id = device_state.device_id AND d.owner_id = auth.uid())
  );

CREATE POLICY device_settings_owner_all ON device_settings
  FOR ALL USING (
    EXISTS (SELECT 1 FROM devices d WHERE d.id = device_settings.device_id AND d.owner_id = auth.uid())
  );

-- Device Commands: owner can read/insert commands for their own devices
CREATE POLICY device_commands_owner_select ON device_commands
  FOR SELECT USING (auth.uid() = owner_id);
CREATE POLICY device_commands_owner_insert ON device_commands
  FOR INSERT WITH CHECK (
    auth.uid() = owner_id AND
    EXISTS (SELECT 1 FROM devices d WHERE d.id = device_commands.device_id AND d.owner_id = auth.uid())
  );

-- Device Events: owner read-only
CREATE POLICY device_events_owner_select ON device_events
  FOR SELECT USING (
    EXISTS (SELECT 1 FROM devices d WHERE d.id = device_events.device_id AND d.owner_id = auth.uid())
  );
