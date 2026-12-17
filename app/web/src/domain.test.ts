import { describe, expect, it } from 'vitest';
import {
  AMBIENT_THEMES,
  GAME_ANIMATIONS,
  INDOOR_SHOWS,
  LIGHTING_MODES,
  MUSIC_REACTIVE_EFFECTS,
  MockTransport,
  RGB_EFFECTS,
  TOTAL_PERIMETER_PIXELS,
  TWINKLE_STYLES,
  applyStatePatch,
  createInitialMockState,
  validateCalibration
} from '@shared/index';

describe('LED Control System shared domain', () => {
  it('defines all 6 lighting modes and exact aligned sub-effect counts', () => {
    expect(LIGHTING_MODES).toHaveLength(6);
    expect(RGB_EFFECTS).toHaveLength(8);
    expect(INDOOR_SHOWS).toHaveLength(10);
    expect(GAME_ANIMATIONS).toHaveLength(10);
    expect(TWINKLE_STYLES).toHaveLength(4);
    expect(AMBIENT_THEMES).toHaveLength(30);
    expect(MUSIC_REACTIVE_EFFECTS).toHaveLength(4);
    expect(TOTAL_PERIMETER_PIXELS).toBe(92);
  });

  it('clamps brightness, speed, and color channels safely', () => {
    const initial = createInitialMockState();
    const updated = applyStatePatch(
      initial,
      { brightness: 999, speed: -20, color: { r: 300, g: -5, b: 128 } },
      'web'
    );
    expect(updated.brightness).toBe(255);
    expect(updated.speed).toBe(0);
    expect(updated.color).toEqual({ r: 255, g: 0, b: 128 });
    expect(updated.lastInputSource).toBe('web');
  });

  it('validates 92-pixel square perimeter calibration', () => {
    expect(
      validateCalibration({
        totalPixels: 92,
        startCorner: 0,
        direction: 'cw',
        pixelOffset: 0,
        edgeLengths: [23, 23, 23, 23]
      }).valid
    ).toBe(true);

    expect(
      validateCalibration({
        totalPixels: 92,
        startCorner: 0,
        direction: 'cw',
        pixelOffset: 0,
        edgeLengths: [20, 20, 20, 20]
      }).valid
    ).toBe(false);
  });

  it('simulates capacitive touch mode switching and notifies subscribers', async () => {
    const transport = new MockTransport();
    const seenModes: number[] = [];
    const unsubscribe = transport.subscribe((s) => seenModes.push(s.mode));

    const next = await transport.simulateTouchSwitch();
    expect(next.mode).toBe(2);
    expect(next.lastInputSource).toBe('touch');
    expect(seenModes).toEqual([2]);

    unsubscribe();
  });
});
