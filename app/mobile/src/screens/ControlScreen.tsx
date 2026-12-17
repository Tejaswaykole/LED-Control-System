import React, { useEffect, useMemo, useState } from 'react';
import { ScrollView, StyleSheet, Text, View } from 'react-native';
import {
  LIGHTING_MODES,
  MockTransport,
  type DeviceState,
  type LightingModeId
} from '@shared/index';
import { ReanimatedModeCard } from '../components/ReanimatedModeCard';
import { ReanimatedPowerButton } from '../components/ReanimatedPowerButton';
import { MOBILE_TOKENS } from '../theme/tokens';

export function ControlScreen() {
  const transport = useMemo(() => new MockTransport(), []);
  const [state, setState] = useState<DeviceState | null>(null);

  useEffect(() => {
    transport.getState().then(setState);
    return transport.subscribe(setState);
  }, [transport]);

  if (!state) {
    return (
      <View style={styles.container}>
        <Text style={styles.subtitle}>Connecting to controller...</Text>
      </View>
    );
  }

  return (
    <ScrollView style={styles.container} contentContainerStyle={styles.content}>
      <Text style={styles.heading}>LED Control Mobile</Text>
      <Text style={styles.subtitle}>
        Transport: {transport.kind.toUpperCase()} · 92px Perimeter · Last: {state.lastInputSource}
      </Text>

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
    marginBottom: 16
  },
  powerWrap: {
    marginBottom: 20
  }
});
