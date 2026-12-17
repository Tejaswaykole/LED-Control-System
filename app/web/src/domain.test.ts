import { describe, expect, it } from 'vitest';
import {
  AMBIENT_THEMES,
  GAME_ANIMATIONS,
  LIGHTING_MODES,
  MockTransport,
  TOTAL_PERIMETER_PIXELS,
  applyStatePatch,
  createInitialMockState,
  validateCalibration
} from '@shared/index';

describe('LED Control System shared domain', () => {
  it('defines all 6 lighting modes, 10 game animations, and 30 ambient themes', () => {
    expect(LIGHTING_MODES).toHaveLength(6);
    expect(GAME_ANIMATIONS).toHaveLength(10);
    expect(AMBIENT_THEMES).toHaveLength(30);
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
