export type LightingModeId = 1 | 2 | 3 | 4 | 5 | 6;

export type InputSource = 'mobile' | 'web' | 'touch' | 'system';

export type PerimeterDirection = 'cw' | 'ccw';

export interface RgbColor {
  r: number;
  g: number;
  b: number;
}

export interface MusicReactiveConfig {
  autoCycle: boolean;
  cycleIntervalSec: number;
  sensitivity: number;
}

export interface PerimeterCalibration {
  totalPixels: 92;
  startCorner: 0 | 1 | 2 | 3;
  direction: PerimeterDirection;
  pixelOffset: number;
  edgeLengths: [number, number, number, number];
}

export interface DeviceState {
  deviceId: string;
  power: boolean;
  brightness: number;
  mode: LightingModeId;
  subEffectId: number;
  color: RgbColor;
  speed: number;
  musicReactive: MusicReactiveConfig;
  calibration: PerimeterCalibration;
  lastInputSource: InputSource;
  updatedAt: string;
}

export type PartialDevicePatch = Partial<
  Omit<DeviceState, 'deviceId' | 'updatedAt' | 'musicReactive' | 'calibration'>
> & {
  musicReactive?: Partial<MusicReactiveConfig>;
  calibration?: Partial<PerimeterCalibration>;
};

export interface LightingModeDefinition {
  id: LightingModeId;
  name: string;
  shortLabel: string;
  description: string;
  subEffectCount: number;
  supportsColor: boolean;
  supportsSpeed: boolean;
  perimeterAware: boolean;
}

export interface SubEffectItem {
  id: number;
  name: string;
  previewColors: [string, string];
}

export type ConnectionStatus = 'connecting' | 'connected' | 'disconnected' | 'offline';

export interface TransportAdapter {
  readonly kind: 'mock' | 'local' | 'cloud';
  getState(): Promise<DeviceState>;
  updateState(patch: PartialDevicePatch, source: InputSource): Promise<DeviceState>;
  simulateTouchSwitch(): Promise<DeviceState>;
  subscribe(listener: (state: DeviceState) => void): () => void;
}
