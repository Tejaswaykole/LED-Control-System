import { useCallback, useEffect, useMemo, useState } from 'react';
import {
  LocalTransport,
  MockTransport,
  type ConnectionStatus,
  type DeviceState,
  type PartialDevicePatch,
  type TransportAdapter
} from '@shared/index';

export type TransportMode = 'mock' | 'local';

const STORAGE_HOST_KEY = 'led_control_device_host';

export function useLedController(transportOverride?: TransportAdapter) {
  const [mode, setMode] = useState<TransportMode>('mock');
  const [deviceHost, setDeviceHost] = useState<string>(() => {
    if (typeof window !== 'undefined' && window.localStorage) {
      return window.localStorage.getItem(STORAGE_HOST_KEY) ?? 'led-control.local';
    }
    return 'led-control.local';
  });
  const [localToken, setLocalToken] = useState<string>('');
  const [connectionStatus, setConnectionStatus] = useState<ConnectionStatus>('connected');
  const [error, setError] = useState<string | null>(null);

  const transport = useMemo<TransportAdapter>(() => {
    if (transportOverride) return transportOverride;
    if (mode === 'local') {
      return new LocalTransport({
        host: deviceHost,
        token: localToken,
        clientSource: 'web'
      });
    }
    return new MockTransport();
  }, [transportOverride, mode, deviceHost, localToken]);

  const [state, setState] = useState<DeviceState | null>(null);
  const [syncing, setSyncing] = useState<boolean>(true);

  useEffect(() => {
    let mounted = true;
    setError(null);
    setSyncing(true);

    let unsubStatus: (() => void) | undefined;
    if (transport instanceof LocalTransport) {
      unsubStatus = transport.subscribeStatus((st) => {
        if (mounted) setConnectionStatus(st);
      });
      transport.connectWebSocket();
    } else {
      setConnectionStatus('connected');
    }

    transport
      .getState()
      .then((initial) => {
        if (mounted) {
          setState(initial);
          setSyncing(false);
        }
      })
      .catch((err: unknown) => {
        if (mounted) {
          setError(err instanceof Error ? err.message : 'Unable to reach ESP32 device');
          setSyncing(false);
        }
      });

    const unsubscribe = transport.subscribe((next) => {
      if (mounted) {
        setState(next);
        setError(null);
      }
    });

    return () => {
      mounted = false;
      unsubscribe();
      unsubStatus?.();
      if (transport instanceof LocalTransport) {
        transport.dispose();
      }
    };
  }, [transport]);

  const saveDeviceHost = useCallback((nextHost: string) => {
    const clean = nextHost.trim() || 'led-control.local';
    setDeviceHost(clean);
    if (typeof window !== 'undefined' && window.localStorage) {
      window.localStorage.setItem(STORAGE_HOST_KEY, clean);
    }
  }, []);

  const updateState = useCallback(
    async (patch: PartialDevicePatch) => {
      setSyncing(true);
      setError(null);
      try {
        const next = await transport.updateState(patch, 'web');
        setState(next);
      } catch (err: unknown) {
        setError(err instanceof Error ? err.message : 'Command failed');
      } finally {
        setSyncing(false);
      }
    },
    [transport]
  );

  const simulateTouch = useCallback(async () => {
    setSyncing(true);
    try {
      const next = await transport.simulateTouchSwitch();
      setState(next);
    } finally {
      setSyncing(false);
    }
  }, [transport]);

  return {
    state,
    syncing,
    transportKind: transport.kind,
    mode,
    setMode,
    deviceHost,
    saveDeviceHost,
    localToken,
    setLocalToken,
    connectionStatus,
    error,
    updateState,
    simulateTouch
  };
}
