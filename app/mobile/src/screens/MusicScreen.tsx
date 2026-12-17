import React from 'react';
import { StyleSheet, Text, View } from 'react-native';
import { MUSIC_REACTIVE_EFFECTS, type DeviceState } from '@shared/index';
import { MOBILE_TOKENS } from '../theme/tokens';

interface MusicScreenProps {
  state: DeviceState;
}

export function MusicScreen({ state }: MusicScreenProps) {
  return (
    <View style={styles.container}>
      <Text style={styles.heading}>KY-037 Music Reactive</Text>
      <Text style={styles.subtitle}>
        {state.musicReactive.autoCycle
          ? `Auto-Cycling every ${state.musicReactive.cycleIntervalSec}s`
          : `Manual Effect #${state.subEffectId}`}
      </Text>
      <Text style={styles.subtitle}>
        Sensitivity: {state.musicReactive.sensitivity} · {MUSIC_REACTIVE_EFFECTS.length} effects
      </Text>
    </View>
  );
}

const styles = StyleSheet.create({
  container: {
    flex: 1,
    backgroundColor: MOBILE_TOKENS.bgCanvas,
    padding: 20
  },
  heading: {
    color: MOBILE_TOKENS.textPrimary,
    fontSize: 20,
    fontWeight: '700',
    marginBottom: 8
  },
  subtitle: {
    color: MOBILE_TOKENS.textSecondary,
    fontSize: 14,
    marginBottom: 6
  }
});
