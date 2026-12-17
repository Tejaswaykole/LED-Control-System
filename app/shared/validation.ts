import { LIGHTING_MODES, TOTAL_PERIMETER_PIXELS, getSubEffectsForMode } from './catalog';
import type {
  DeviceState,
  InputSource,
  LightingModeId,
  PartialDevicePatch,
  PerimeterCalibration,
  RgbColor
} from './types';

export function clampByte(value: number): number {
  if (!Number.isFinite(value)) return 0;
  return Math.max(0, Math.min(255, Math.round(value)));
}

export function clampColor(color: Partial<RgbColor>, fallback: RgbColor): RgbColor {
  return {
    r: color.r !== undefined ? clampByte(color.r) : fallback.r,
    g: color.g !== undefined ? clampByte(color.g) : fallback.g,
    b: color.b !== undefined ? clampByte(color.b) : fallback.b
  };
}

export function isValidModeId(mode: number): mode is LightingModeId {
  return LIGHTING_MODES.some((m) => m.id === mode);
}

export function validateCalibration(calibration: PerimeterCalibration): {
  valid: boolean;
  error?: string;
} {
  if (calibration.totalPixels !== TOTAL_PERIMETER_PIXELS) {
    return { valid: false, error: `totalPixels must be ${TOTAL_PERIMETER_PIXELS}.` };
  }
  if (calibration.startCorner < 0 || calibration.startCorner > 3) {
    return { valid: false, error: 'startCorner must be between 0 and 3.' };
  }
  if (calibration.pixelOffset < 0 || calibration.pixelOffset >= TOTAL_PERIMETER_PIXELS) {
    return { valid: false, error: 'pixelOffset must be between 0 and 91.' };
  }
  const sum = calibration.edgeLengths.reduce((acc, n) => acc + n, 0);
  if (sum !== TOTAL_PERIMETER_PIXELS || calibration.edgeLengths.some((n) => n < 1)) {
    return {
      valid: false,
      error: `All 4 edgeLengths must be >= 1 and sum to ${TOTAL_PERIMETER_PIXELS} (got ${sum}).`
    };
  }
  return { valid: true };
}

export function applyStatePatch(
  current: DeviceState,
  patch: PartialDevicePatch,
  source: InputSource
): DeviceState {
  const nextMode: LightingModeId =
    patch.mode !== undefined && isValidModeId(patch.mode) ? patch.mode : current.mode;

  const maxSubEffect = getSubEffectsForMode(nextMode).length;
  const rawSubEffect = patch.subEffectId ?? (nextMode !== current.mode ? 1 : current.subEffectId);
  const nextSubEffect = Math.max(1, Math.min(maxSubEffect, Math.round(rawSubEffect)));

  const nextCalibration: PerimeterCalibration = patch.calibration
    ? {
        ...current.calibration,
        ...patch.calibration,
        totalPixels: TOTAL_PERIMETER_PIXELS,
        pixelOffset:
          patch.calibration.pixelOffset !== undefined
            ? Math.max(0, Math.min(91, Math.round(patch.calibration.pixelOffset)))
            : current.calibration.pixelOffset
      }
    : current.calibration;

  const calibrationCheck = validateCalibration(nextCalibration);
  const safeCalibration = calibrationCheck.valid ? nextCalibration : current.calibration;

  return {
    ...current,
    power: patch.power ?? current.power,
    brightness: patch.brightness !== undefined ? clampByte(patch.brightness) : current.brightness,
    mode: nextMode,
    subEffectId: nextSubEffect,
    color: patch.color ? clampColor(patch.color, current.color) : current.color,
    speed: patch.speed !== undefined ? clampByte(patch.speed) : current.speed,
    musicReactive: patch.musicReactive
      ? {
          autoCycle: patch.musicReactive.autoCycle ?? current.musicReactive.autoCycle,
          cycleIntervalSec:
            patch.musicReactive.cycleIntervalSec !== undefined
              ? Math.max(5, Math.min(300, Math.round(patch.musicReactive.cycleIntervalSec)))
              : current.musicReactive.cycleIntervalSec,
          sensitivity:
            patch.musicReactive.sensitivity !== undefined
              ? clampByte(patch.musicReactive.sensitivity)
              : current.musicReactive.sensitivity
        }
      : current.musicReactive,
    calibration: safeCalibration,
    lastInputSource: source,
    updatedAt: new Date().toISOString()
  };
}
