import { useCallback, useEffect, useMemo, useState } from 'react';
import {
  MockTransport,
  type DeviceState,
  type PartialDevicePatch,
  type TransportAdapter
} from '@shared/index';

export function useLedController(transportOverride?: TransportAdapter) {
  const transport = useMemo(() => transportOverride ?? new MockTransport(), [transportOverride]);
  const [state, setState] = useState<DeviceState | null>(null);
  const [syncing, setSyncing] = useState<boolean>(true);

  useEffect(() => {
    let mounted = true;
    transport.getState().then((initial) => {
      if (mounted) {
        setState(initial);
        setSyncing(false);
      }
    });
    const unsubscribe = transport.subscribe((next) => {
      if (mounted) {
        setState(next);
      }
    });
    return () => {
      mounted = false;
      unsubscribe();
    };
  }, [transport]);

  const updateState = useCallback(
    async (patch: PartialDevicePatch) => {
      setSyncing(true);
      try {
        const next = await transport.updateState(patch, 'web');
        setState(next);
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
    updateState,
    simulateTouch
  };
}
