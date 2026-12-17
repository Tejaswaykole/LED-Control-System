import React, { useEffect, useMemo, useState } from 'react';
import { ScrollView, StyleSheet, Text, TextInput, View } from 'react-native';
import {
  LIGHTING_MODES,
  LocalTransport,
  MockTransport,
  type ConnectionStatus,
  type DeviceState,
  type LightingModeId
} from '@shared/index';
import { ReanimatedModeCard } from '../components/ReanimatedModeCard';
import { ReanimatedPowerButton } from '../components/ReanimatedPowerButton';
import { MOBILE_TOKENS } from '../theme/tokens';

export function ControlScreen() {
  const [useLocal, setUseLocal] = useState(false);
  const [deviceHost, setDeviceHost] = useState('led-control.local');
  const [connStatus, setConnStatus] = useState<ConnectionStatus>('connected');

  const transport = useMemo(() => {
    if (!useLocal) return new MockTransport();
    return new LocalTransport({ host: deviceHost, clientSource: 'mobile' });
  }, [useLocal, deviceHost]);

  const [state, setState] = useState<DeviceState | null>(null);

  useEffect(() => {
    let mounted = true;
    let unsubStatus: (() => void) | undefined;

    if (transport instanceof LocalTransport) {
      unsubStatus = transport.subscribeStatus((s) => {
        if (mounted) setConnStatus(s);
      });
      transport.connectWebSocket();
    } else {
      setConnStatus('connected');
    }

    transport
      .getState()
      .then((initial) => {
        if (mounted) setState(initial);
      })
      .catch(() => {
        if (mounted) setConnStatus('offline');
      });

    const unsub = transport.subscribe((next) => {
      if (mounted) setState(next);
    });

    return () => {
      mounted = false;
      unsub();
      unsubStatus?.();
      if (transport instanceof LocalTransport) transport.dispose();
    };
  }, [transport]);

  if (!state) {
    return (
      <View style={styles.container}>
        <Text style={styles.subtitle}>Connecting to controller ({connStatus})...</Text>
      </View>
    );
  }

  return (
    <ScrollView style={styles.container} contentContainerStyle={styles.content}>
      <Text style={styles.heading}>LED Control Mobile</Text>
      <Text style={styles.subtitle}>
        {transport.kind.toUpperCase()} ({connStatus.toUpperCase()}) · 92px Perimeter · Last:{' '}
        {state.lastInputSource}
      </Text>

      <View style={styles.hostRow}>
        <TextInput
          style={styles.hostInput}
          value={deviceHost}
          onChangeText={setDeviceHost}
          placeholder="led-control.local or manual IP (e.g. 192.168.4.1)"
          placeholderTextColor={MOBILE_TOKENS.textSecondary}
          autoCapitalize="none"
          autoCorrect={false}
        />
        <Text style={styles.toggleLink} onPress={() => setUseLocal((v) => !v)}>
          {useLocal ? 'Use Mock' : 'Connect LAN'}
        </Text>
      </View>

      <View style={styles.powerWrap}>
        <ReanimatedPowerButton
          power={state.power}
          onToggle={() => transport.updateState({ power: !state.power }, 'mobile')}
        />
      </View>

      {LIGHTING_MODES.map((mode) => (
        <ReanimatedModeCard
          key={mode.id}
          mode={mode}
          active={state.mode === mode.id}
          onSelect={() =>
            transport.updateState({ mode: mode.id as LightingModeId, power: true }, 'mobile')
          }
        />
      ))}
    </ScrollView>
  );
}

const styles = StyleSheet.create({
  container: {
    flex: 1,
    backgroundColor: MOBILE_TOKENS.bgCanvas
  },
  content: {
    padding: 20
  },
  heading: {
    color: MOBILE_TOKENS.textPrimary,
    fontSize: 22,
    fontWeight: '700'
  },
  subtitle: {
    color: MOBILE_TOKENS.textSecondary,
    fontSize: 13,
    marginTop: 4,
    marginBottom: 12
  },
  hostRow: {
    flexDirection: 'row',
    alignItems: 'center',
    gap: 10,
    marginBottom: 16
  },
  hostInput: {
    flex: 1,
    backgroundColor: MOBILE_TOKENS.bgSurface,
    borderColor: MOBILE_TOKENS.borderSubtle,
    borderWidth: 1,
    borderRadius: 10,
    color: MOBILE_TOKENS.textPrimary,
    paddingHorizontal: 12,
    paddingVertical: 8,
    fontSize: 13
  },
  toggleLink: {
    color: MOBILE_TOKENS.accentCyan,
    fontWeight: '600',
    fontSize: 13
  },
  powerWrap: {
    marginBottom: 20
  }
});
