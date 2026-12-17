import type {
  ConnectionStatus,
  DeviceState,
  InputSource,
  PartialDevicePatch,
  TransportAdapter
} from './types';
import { createInitialMockState } from './mockTransport';
import { applyStatePatch } from './validation';

export interface CloudTransportOptions {
  baseUrl: string;
  deviceId: string;
  clientSource: 'web' | 'mobile';
  accessToken?: string;
}

export interface CloudAuthSession {
  accessToken: string;
  ownerEmail: string;
  expiresIn: number;
}

export class CloudTransport implements TransportAdapter {
  readonly kind = 'cloud' as const;
  private baseUrl: string;
  private deviceId: string;
  private clientSource: 'web' | 'mobile';
  private accessToken: string;
  private state: DeviceState = createInitialMockState();
  private deviceOnline = false;
  private lastCommandStatus = 'NONE';
  private listeners = new Set<(state: DeviceState) => void>();
  private statusListeners = new Set<(status: ConnectionStatus) => void>();
  private connectionStatus: ConnectionStatus = 'disconnected';
  private commandSeq = 0;

  constructor(options: CloudTransportOptions) {
    this.baseUrl = options.baseUrl.replace(/\/+$/, '');
    this.deviceId = options.deviceId;
    this.clientSource = options.clientSource;
    this.accessToken = options.accessToken ?? '';
  }

  isAuthenticated(): boolean {
    return this.accessToken.length > 0;
  }

  isDeviceOnline(): boolean {
    return this.deviceOnline;
  }

  getLastCommandStatus(): string {
    return this.lastCommandStatus;
  }

  setAccessToken(token: string): void {
    this.accessToken = token;
  }

  async login(email: string, password: string): Promise<CloudAuthSession> {
    const res = await fetch(`${this.baseUrl}/api/cloud/v1/auth/login`, {
      method: 'POST',
      headers: { 'Content-Type': 'application/json' },
      body: JSON.stringify({ email, password })
    });
    const data = (await res.json()) as Record<string, unknown>;
    if (!res.ok) {
      throw new Error(String(data.detail ?? 'Cloud login failed'));
    }
    this.accessToken = String(data.access_token ?? '');
    this.setStatus('connected');
    return {
      accessToken: this.accessToken,
      ownerEmail: email,
      expiresIn: Number(data.expires_in ?? 3600)
    };
  }

  async logout(): Promise<void> {
    if (this.accessToken) {
      await fetch(`${this.baseUrl}/api/cloud/v1/auth/logout`, {
        method: 'POST',
        headers: { Authorization: `Bearer ${this.accessToken}` }
      }).catch(() => {});
    }
    this.accessToken = '';
    this.setStatus('disconnected');
  }

  async getState(): Promise<DeviceState> {
    const res = await fetch(`${this.baseUrl}/api/cloud/v1/devices/${this.deviceId}/state`, {
      headers: this.authHeaders()
    });
    const data = (await res.json()) as Record<string, unknown>;
    if (!res.ok) {
      this.setStatus(res.status === 401 ? 'disconnected' : 'offline');
      throw new Error(String(data.detail ?? `HTTP ${res.status}`));
    }
    this.deviceOnline = Boolean(data.online);
    this.setStatus(this.deviceOnline ? 'connected' : 'offline');

    const reported = (data.reported_state as Record<string, unknown> | undefined) ?? {};
    this.state = {
      ...this.state,
      deviceId: this.deviceId,
      power: typeof reported.power === 'boolean' ? reported.power : this.state.power,
      brightness:
        typeof reported.brightness === 'number' ? reported.brightness : this.state.brightness,
      mode: (typeof reported.mode === 'number' ? reported.mode : this.state.mode) as DeviceState['mode'],
      subEffectId:
        typeof reported.subEffectId === 'number' ? reported.subEffectId : this.state.subEffectId,
      updatedAt: new Date().toISOString()
    };
    this.emit();
    return this.state;
  }

  async updateState(patch: PartialDevicePatch, _source: InputSource): Promise<DeviceState> {
    const { commandType, payload } = this.mapPatchToCommand(patch);
    const commandId = `cmd-${this.clientSource}-${Date.now()}-${++this.commandSeq}`;
    const res = await fetch(`${this.baseUrl}/api/cloud/v1/devices/${this.deviceId}/commands`, {
      method: 'POST',
      headers: {
        'Content-Type': 'application/json',
        ...this.authHeaders()
      },
      body: JSON.stringify({
        command_id: commandId,
        command_type: commandType,
        payload,
        ttl_seconds: 30
      })
    });
    const data = (await res.json()) as Record<string, unknown>;
    if (!res.ok) {
      throw new Error(String(data.detail ?? `HTTP ${res.status}`));
    }
    this.lastCommandStatus = String(data.status ?? 'PUBLISHED');
    // Only update local optimistic view if device is online & published; ESP32 reported_state remains authority
    if (this.lastCommandStatus === 'PUBLISHED') {
      this.state = applyStatePatch(this.state, patch, this.clientSource);
      this.emit();
    }
    return this.state;
  }

  async simulateTouchSwitch(): Promise<DeviceState> {
    const nextMode = ((this.state.mode % 6) + 1) as DeviceState['mode'];
    return this.updateState({ mode: nextMode, power: true }, this.clientSource);
  }

  subscribe(listener: (state: DeviceState) => void): () => void {
    this.listeners.add(listener);
    return () => this.listeners.delete(listener);
  }

  subscribeStatus(listener: (status: ConnectionStatus) => void): () => void {
    this.statusListeners.add(listener);
    listener(this.connectionStatus);
    return () => this.statusListeners.delete(listener);
  }

  private authHeaders(): Record<string, string> {
    return this.accessToken ? { Authorization: `Bearer ${this.accessToken}` } : {};
  }

  private mapPatchToCommand(patch: PartialDevicePatch): {
    commandType: string;
    payload: Record<string, unknown>;
  } {
    if (patch.power !== undefined) {
      return { commandType: 'set_power', payload: { power: patch.power } };
    }
    if (patch.brightness !== undefined) {
      return { commandType: 'set_brightness', payload: { brightness: patch.brightness } };
    }
    if (patch.mode !== undefined) {
      return { commandType: 'set_mode', payload: { mode: patch.mode } };
    }
    if (patch.subEffectId !== undefined) {
      return this.state.mode === 5
        ? { commandType: 'set_theme', payload: { themeId: patch.subEffectId } }
        : { commandType: 'set_effect', payload: { subEffectId: patch.subEffectId } };
    }
    if (patch.musicReactive !== undefined) {
      return { commandType: 'set_music_config', payload: patch.musicReactive as Record<string, unknown> };
    }
    return { commandType: 'set_settings', payload: patch as Record<string, unknown> };
  }

  private emit(): void {
    for (const l of this.listeners) l(this.state);
  }

  private setStatus(status: ConnectionStatus): void {
    if (this.connectionStatus === status) return;
    this.connectionStatus = status;
    for (const l of this.statusListeners) l(status);
  }
}
