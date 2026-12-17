import type { DeviceState, InputSource, LightingModeId, PartialDevicePatch, TransportAdapter } from './types';
import { applyStatePatch } from './validation';

export function createInitialMockState(): DeviceState {
  return {
    deviceId: 'esp32-led-92px-mock',
    power: true,
    brightness: 185,
    mode: 1,
    subEffectId: 1,
    color: { r: 56, g: 189, b: 248 },
    speed: 140,
    musicReactive: {
      autoCycle: true,
      cycleIntervalSec: 30,
      sensitivity: 165
    },
    calibration: {
      totalPixels: 92,
      startCorner: 0,
      direction: 'cw',
      pixelOffset: 0,
      edgeLengths: [23, 23, 23, 23]
    },
    lastInputSource: 'system',
    updatedAt: new Date().toISOString()
  };
}

export class MockTransport implements TransportAdapter {
  readonly kind = 'mock' as const;
  private state: DeviceState;
  private listeners = new Set<(state: DeviceState) => void>();

  constructor(initialState: DeviceState = createInitialMockState()) {
    this.state = initialState;
  }

  async getState(): Promise<DeviceState> {
    return this.state;
  }

  async updateState(patch: PartialDevicePatch, source: InputSource): Promise<DeviceState> {
    this.state = applyStatePatch(this.state, patch, source);
    this.emit();
    return this.state;
  }

  async simulateTouchSwitch(): Promise<DeviceState> {
    const nextMode = ((this.state.mode % 6) + 1) as LightingModeId;
    return this.updateState({ mode: nextMode, power: true }, 'touch');
  }

  subscribe(listener: (state: DeviceState) => void): () => void {
    this.listeners.add(listener);
    return () => {
      this.listeners.delete(listener);
    };
  }

  private emit(): void {
    for (const listener of this.listeners) {
      listener(this.state);
    }
  }
}
