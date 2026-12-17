import { afterEach, describe, expect, it, vi } from 'vitest';
import { CloudTransport, HybridTransport, LocalTransport } from '@shared/index';

describe('CloudTransport & HybridTransport (Phase 6)', () => {
  afterEach(() => {
    vi.unstubAllGlobals();
  });

  it('authenticates owner and tracks command acknowledgement', async () => {
    const fetchMock = vi
      .fn()
      .mockResolvedValueOnce({
        ok: true,
        json: async () => ({ access_token: 'jwt-owner-123', expires_in: 3600 })
      })
      .mockResolvedValueOnce({
        ok: true,
        json: async () => ({ command_id: 'cmd-1', status: 'PUBLISHED' })
      });
    vi.stubGlobal('fetch', fetchMock);

    const cloud = new CloudTransport({
      baseUrl: 'https://cloud.example.com',
      deviceId: 'esp32-led-92px',
      clientSource: 'web'
    });

    const session = await cloud.login('owner@example.com', 'StrongPassword123!');
    expect(session.accessToken).toBe('jwt-owner-123');
    expect(cloud.isAuthenticated()).toBe(true);

    await cloud.updateState({ brightness: 155 }, 'web');
    expect(cloud.getLastCommandStatus()).toBe('PUBLISHED');
  });

  it('prefers local API when reachable and falls back to cloud without duplicate commands', async () => {
    const local = new LocalTransport({ host: '192.168.1.50', clientSource: 'mobile' });
    const cloud = new CloudTransport({
      baseUrl: 'https://cloud.example.com',
      deviceId: 'esp32-led-92px',
      clientSource: 'mobile',
      accessToken: 'jwt-owner-123'
    });

    const localSpy = vi.spyOn(local, 'getState').mockRejectedValueOnce(new Error('LAN unreachable'));
    const cloudSpy = vi.spyOn(cloud, 'getState').mockResolvedValueOnce({
      deviceId: 'esp32-led-92px',
      power: true,
      brightness: 155,
      mode: 4,
      subEffectId: 1,
      color: { r: 56, g: 189, b: 248 },
      speed: 140,
      musicReactive: { autoCycle: true, cycleIntervalSec: 30, sensitivity: 165 },
      calibration: {
        totalPixels: 92,
        startCorner: 0,
        direction: 'cw',
        pixelOffset: 0,
        edgeLengths: [23, 23, 23, 23]
      },
      lastInputSource: 'touch',
      updatedAt: new Date().toISOString()
    });

    const hybrid = new HybridTransport(local, cloud);
    const state = await hybrid.getState();

    expect(localSpy).toHaveBeenCalledTimes(1);
    expect(cloudSpy).toHaveBeenCalledTimes(1);
    expect(hybrid.getActiveRoute()).toBe('cloud');
    expect(state.mode).toBe(4);
  });
});
