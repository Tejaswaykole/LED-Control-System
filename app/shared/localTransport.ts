import type {
  ConnectionStatus,
  DeviceState,
  InputSource,
  PartialDevicePatch,
  TransportAdapter
} from './types';
import { createInitialMockState } from './mockTransport';

export interface LocalTransportOptions {
  host: string;
  httpPort?: number;
  wsPort?: number;
  token?: string;
  clientSource: 'web' | 'mobile';
  timeoutMs?: number;
  reconnectDelayMs?: number;
}

export interface WsMessage {
  type: 'state_snapshot' | 'state_update';
  protocolVersion: number;
  payload: Record<string, unknown>;
}

function normalizeDeviceState(raw: Record<string, unknown>, fallback: DeviceState): DeviceState {
  const cal = (raw.calibration as Record<string, unknown> | undefined) ?? {};
  const music = (raw.musicReactive as Record<string, unknown> | undefined) ?? {};
  const color = (raw.color as Record<string, unknown> | undefined) ?? {};
  const edges = Array.isArray(cal.edgeLengths) && cal.edgeLengths.length === 4
    ? (cal.edgeLengths.map(Number) as [number, number, number, number])
    : fallback.calibration.edgeLengths;

  return {
    deviceId: typeof raw.deviceId === 'string' ? raw.deviceId : fallback.deviceId,
    power: typeof raw.power === 'boolean' ? raw.power : fallback.power,
    brightness: typeof raw.brightness === 'number' ? raw.brightness : fallback.brightness,
    mode: (typeof raw.mode === 'number' ? raw.mode : fallback.mode) as DeviceState['mode'],
    subEffectId: typeof raw.subEffectId === 'number' ? raw.subEffectId : fallback.subEffectId,
    color: {
      r: typeof color.r === 'number' ? color.r : fallback.color.r,
      g: typeof color.g === 'number' ? color.g : fallback.color.g,
      b: typeof color.b === 'number' ? color.b : fallback.color.b
    },
    speed: typeof raw.speed === 'number' ? raw.speed : fallback.speed,
    musicReactive: {
      autoCycle: typeof music.autoCycle === 'boolean' ? music.autoCycle : fallback.musicReactive.autoCycle,
      cycleIntervalSec:
        typeof music.cycleIntervalSec === 'number'
          ? music.cycleIntervalSec
          : fallback.musicReactive.cycleIntervalSec,
      sensitivity:
        typeof music.sensitivity === 'number' ? music.sensitivity : fallback.musicReactive.sensitivity
    },
    calibration: {
      totalPixels: 92,
      startCorner: (typeof cal.startCorner === 'number'
        ? cal.startCorner % 4
        : fallback.calibration.startCorner) as 0 | 1 | 2 | 3,
      direction: cal.direction === 'ccw' ? 'ccw' : 'cw',
      pixelOffset: typeof cal.pixelOffset === 'number' ? cal.pixelOffset : fallback.calibration.pixelOffset,
      edgeLengths: edges
    },
    lastInputSource: (typeof raw.lastInputSource === 'string'
      ? raw.lastInputSource
      : fallback.lastInputSource) as InputSource,
    updatedAt: new Date().toISOString()
  };
}

export class LocalTransport implements TransportAdapter {
  readonly kind = 'local' as const;
  private options: Required<LocalTransportOptions>;
  private state: DeviceState = createInitialMockState();
  private lastRevision = 0;
  private connectionStatus: ConnectionStatus = 'disconnected';
  private listeners = new Set<(state: DeviceState) => void>();
  private statusListeners = new Set<(status: ConnectionStatus) => void>();
  private ws: WebSocket | null = null;
  private reconnectTimer: ReturnType<typeof setTimeout> | null = null;
  private disposed = false;

  constructor(options: LocalTransportOptions) {
    this.options = {
      host: options.host.trim() || 'led-control.local',
      httpPort: options.httpPort ?? 80,
      wsPort: options.wsPort ?? 81,
      token: options.token ?? '',
      clientSource: options.clientSource,
      timeoutMs: options.timeoutMs ?? 5000,
      reconnectDelayMs: options.reconnectDelayMs ?? 3000
    };
  }

  getConnectionStatus(): ConnectionStatus {
    return this.connectionStatus;
  }

  subscribeStatus(listener: (status: ConnectionStatus) => void): () => void {
    this.statusListeners.add(listener);
    listener(this.connectionStatus);
    return () => {
      this.statusListeners.delete(listener);
    };
  }

  connectWebSocket(): void {
    if (this.disposed || typeof WebSocket === 'undefined') return;
    this.clearReconnect();
    this.setStatus('connecting');

    const wsUrl = `ws://${this.options.host}:${this.options.wsPort}`;
    const socket = new WebSocket(wsUrl);
    this.ws = socket;

    socket.onopen = () => {
      if (this.disposed) {
        socket.close();
        return;
      }
      this.setStatus('connected');
    };

    socket.onmessage = (event) => {
      try {
        const msg = JSON.parse(String(event.data)) as WsMessage;
        if (
          (msg.type === 'state_snapshot' || msg.type === 'state_update') &&
          msg.payload &&
          typeof msg.payload === 'object'
        ) {
          this.applyRemotePayload(msg.payload);
        }
      } catch {
        // Ignore malformed frames cleanly
      }
    };

    socket.onerror = () => {
      this.setStatus('disconnected');
    };

    socket.onclose = () => {
      this.ws = null;
      if (!this.disposed) {
        this.setStatus('disconnected');
        this.reconnectTimer = setTimeout(() => this.connectWebSocket(), this.options.reconnectDelayMs);
      }
    };
  }

  dispose(): void {
    this.disposed = true;
    this.clearReconnect();
    if (this.ws) {
      this.ws.close();
      this.ws = null;
    }
    this.setStatus('offline');
  }

  async getState(): Promise<DeviceState> {
    const raw = await this.requestJson('GET', '/api/v1/status');
    this.applyRemotePayload(raw);
    return this.state;
  }

  async updateState(patch: PartialDevicePatch, source: InputSource): Promise<DeviceState> {
    let latestRaw: Record<string, unknown> | null = null;

    if (patch.power !== undefined) {
      latestRaw = await this.requestJson('POST', '/api/v1/power', { power: patch.power }, source);
    }
    if (patch.brightness !== undefined) {
      latestRaw = await this.requestJson(
        'POST',
        '/api/v1/brightness',
        { brightness: patch.brightness },
        source
      );
    }
    if (patch.mode !== undefined) {
      latestRaw = await this.requestJson('POST', '/api/v1/mode', { mode: patch.mode }, source);
    }
    if (patch.subEffectId !== undefined) {
      if (patch.mode === 5 || (patch.mode === undefined && this.state.mode === 5)) {
        latestRaw = await this.requestJson(
          'POST',
          '/api/v1/theme',
          { themeId: patch.subEffectId },
          source
        );
      } else {
        latestRaw = await this.requestJson(
          'POST',
          '/api/v1/effect',
          { subEffectId: patch.subEffectId },
          source
        );
      }
    }
    if (patch.musicReactive !== undefined) {
      latestRaw = await this.requestJson(
        'POST',
        '/api/v1/music/config',
        patch.musicReactive,
        source
      );
    }
    if (patch.speed !== undefined || patch.color !== undefined || patch.calibration !== undefined) {
      latestRaw = await this.requestJson(
        'POST',
        '/api/v1/settings',
        {
          ...(patch.speed !== undefined ? { speed: patch.speed } : {}),
          ...(patch.color !== undefined ? { color: patch.color } : {}),
          ...(patch.calibration !== undefined ? { calibration: patch.calibration } : {})
        },
        source
      );
    }

    if (latestRaw) {
      this.applyRemotePayload(latestRaw);
    }
    return this.state;
  }

  async simulateTouchSwitch(): Promise<DeviceState> {
    // Physical touch happens on ESP32 hardware; fallback cycles mode via REST
    const nextMode = ((this.state.mode % 6) + 1) as DeviceState['mode'];
    return this.updateState({ mode: nextMode, power: true }, this.options.clientSource);
  }

  subscribe(listener: (state: DeviceState) => void): () => void {
    this.listeners.add(listener);
    return () => {
      this.listeners.delete(listener);
    };
  }

  private async requestJson(
    method: 'GET' | 'POST',
    path: string,
    body?: unknown,
    source: InputSource = this.options.clientSource
  ): Promise<Record<string, unknown>> {
    const controller = new AbortController();
    const timer = setTimeout(() => controller.abort(), this.options.timeoutMs);
    const url = `http://${this.options.host}:${this.options.httpPort}${path}`;

    try {
      const headers: Record<string, string> = {
        'Content-Type': 'application/json',
        'X-Client-Source': source
      };
      if (this.options.token) {
        headers.Authorization = `Bearer ${this.options.token}`;
      }

      const res = await fetch(url, {
        method,
        headers,
        body: body !== undefined ? JSON.stringify(body) : undefined,
        signal: controller.signal
      });

      const data = (await res.json()) as Record<string, unknown>;
      if (!res.ok) {
        const err = (data.error as { message?: string } | undefined)?.message ?? `HTTP ${res.status}`;
        throw new Error(err);
      }
      return data;
    } catch (err) {
      this.setStatus('disconnected');
      throw err;
    } finally {
      clearTimeout(timer);
    }
  }

  private applyRemotePayload(payload: Record<string, unknown>): void {
    const rev = typeof payload.revision === 'number' ? payload.revision : 0;
    if (rev > 0 && rev < this.lastRevision) {
      // Stale state protection: never overwrite newer ESP32 revision
      return;
    }
    if (rev > 0) {
      this.lastRevision = rev;
    }
    this.state = normalizeDeviceState(payload, this.state);
    for (const listener of this.listeners) {
      listener(this.state);
    }
  }

  private setStatus(status: ConnectionStatus): void {
    if (this.connectionStatus === status) return;
    this.connectionStatus = status;
    for (const listener of this.statusListeners) {
      listener(status);
    }
  }

  private clearReconnect(): void {
    if (this.reconnectTimer !== null) {
      clearTimeout(this.reconnectTimer);
      this.reconnectTimer = null;
    }
  }
}
