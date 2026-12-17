import type { DeviceState, InputSource, PartialDevicePatch, TransportAdapter } from './types';
import { CloudTransport } from './cloudTransport';
import { LocalTransport } from './localTransport';

export type ActiveRoute = 'local' | 'cloud' | 'offline';

export class HybridTransport implements TransportAdapter {
  readonly kind = 'local' as const;
  private local: LocalTransport;
  private cloud: CloudTransport;
  private activeRoute: ActiveRoute = 'offline';
  private listeners = new Set<(state: DeviceState) => void>();

  constructor(local: LocalTransport, cloud: CloudTransport) {
    this.local = local;
    this.cloud = cloud;
    this.local.subscribe((s) => {
      if (this.activeRoute === 'local') this.emit(s);
    });
    this.cloud.subscribe((s) => {
      if (this.activeRoute === 'cloud') this.emit(s);
    });
  }

  getActiveRoute(): ActiveRoute {
    return this.activeRoute;
  }

  async getState(): Promise<DeviceState> {
    try {
      const localState = await this.local.getState();
      this.activeRoute = 'local';
      this.emit(localState);
      return localState;
    } catch {
      const cloudState = await this.cloud.getState();
      this.activeRoute = 'cloud';
      this.emit(cloudState);
      return cloudState;
    }
  }

  async updateState(patch: PartialDevicePatch, source: InputSource): Promise<DeviceState> {
    // Prefer local API when reachable; fall back to cloud without sending duplicate commands
    if (this.activeRoute !== 'cloud') {
      try {
        const next = await this.local.updateState(patch, source);
        this.activeRoute = 'local';
        return next;
      } catch {
        // Fall through to cloud only if local failed before applying
      }
    }
    const cloudNext = await this.cloud.updateState(patch, source);
    this.activeRoute = 'cloud';
    return cloudNext;
  }

  async simulateTouchSwitch(): Promise<DeviceState> {
    return this.activeRoute === 'cloud'
      ? this.cloud.simulateTouchSwitch()
      : this.local.simulateTouchSwitch();
  }

  subscribe(listener: (state: DeviceState) => void): () => void {
    this.listeners.add(listener);
    return () => this.listeners.delete(listener);
  }

  private emit(state: DeviceState): void {
    for (const l of this.listeners) l(state);
  }
}
