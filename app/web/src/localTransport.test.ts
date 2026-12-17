import { afterEach, describe, expect, it, vi } from 'vitest';
import { LocalTransport } from '@shared/index';

describe('LocalTransport (Phase 5 REST + WebSocket)', () => {
  afterEach(() => {
    vi.unstubAllGlobals();
  });

  it('fetches status and sends authenticated REST commands', async () => {
    const fetchMock = vi.fn().mockResolvedValue({
      ok: true,
      json: async () => ({
        deviceId: 'esp32-led-92px',
        power: true,
        brightness: 155,
        mode: 5,
        subEffectId: 12,
        color: { r: 56, g: 189, b: 248 },
        speed: 140,
        musicReactive: { autoCycle: false, cycleIntervalSec: 30, sensitivity: 165 },
        calibration: {
          totalPixels: 92,
          startCorner: 0,
          direction: 'cw',
          pixelOffset: 0,
          edgeLengths: [23, 23, 23, 23]
        },
        lastInputSource: 'web',
        revision: 4
      })
    });
    vi.stubGlobal('fetch', fetchMock);

    const transport = new LocalTransport({
      host: '192.168.1.50',
      token: 'local-secret',
      clientSource: 'web'
    });

    const state = await transport.getState();
    expect(state.mode).toBe(5);
    expect(state.subEffectId).toBe(12);

    await transport.updateState({ brightness: 180 }, 'web');
    expect(fetchMock).toHaveBeenCalledWith(
      'http://192.168.1.50:80/api/v1/brightness',
      expect.objectContaining({
        method: 'POST',
        headers: expect.objectContaining({
          Authorization: 'Bearer local-secret',
          'X-Client-Source': 'web'
        })
      })
    );
  });

  it('synchronizes WebSocket state_snapshot, touch updates, and ignores stale revisions', () => {
    type MockSocket = {
      onopen?: () => void;
      onmessage?: (ev: { data: string }) => void;
      close: () => void;
    };
    const sockets: MockSocket[] = [];

    class MockWs {
      onopen?: () => void;
      onmessage?: (ev: { data: string }) => void;
      onerror?: () => void;
      onclose?: () => void;
      constructor() {
        sockets.push(this);
      }
      close() {}
    }

    vi.stubGlobal('WebSocket', MockWs);

    const transport = new LocalTransport({
      host: 'led-control.local',
      clientSource: 'mobile'
    });

    const seenModes: number[] = [];
    transport.subscribe((s) => seenModes.push(s.mode));
    transport.connectWebSocket();

    const socketInstance = sockets[0];
    socketInstance?.onopen?.();
    expect(transport.getConnectionStatus()).toBe('connected');

    // Initial snapshot rev 5 -> mode 2
    socketInstance?.onmessage?.({
      data: JSON.stringify({
        type: 'state_snapshot',
        protocolVersion: 1,
        payload: { mode: 2, revision: 5, lastInputSource: 'system' }
      })
    });

    // Touch update rev 6 -> mode 3
    socketInstance?.onmessage?.({
      data: JSON.stringify({
        type: 'state_update',
        protocolVersion: 1,
        payload: { mode: 3, revision: 6, lastInputSource: 'touch' }
      })
    });

    // Stale rev 4 -> must be ignored!
    socketInstance?.onmessage?.({
      data: JSON.stringify({
        type: 'state_update',
        protocolVersion: 1,
        payload: { mode: 1, revision: 4, lastInputSource: 'web' }
      })
    });

    expect(seenModes).toEqual([2, 3]);
    transport.dispose();
  });
});
