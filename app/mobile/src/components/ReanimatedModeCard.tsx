import React from 'react';
import { Pressable, StyleSheet, Text } from 'react-native';
import Animated, {
  useAnimatedStyle,
  useReducedMotion,
  useSharedValue,
  withSpring
} from 'react-native-reanimated';
import type { LightingModeDefinition } from '@shared/index';
import { MOBILE_TOKENS } from '../theme/tokens';

interface ReanimatedModeCardProps {
  mode: LightingModeDefinition;
  active: boolean;
  onSelect: () => void;
}

export function ReanimatedModeCard({ mode, active, onSelect }: ReanimatedModeCardProps) {
  const reducedMotion = useReducedMotion();
  const scale = useSharedValue(1);

  const animatedStyle = useAnimatedStyle(() => ({
    transform: [{ scale: scale.value }]
  }));

  return (
    <Pressable
      onPress={onSelect}
      onPressIn={() => {
        if (!reducedMotion) scale.value = withSpring(0.97, { damping: 18, stiffness: 260 });
      }}
      onPressOut={() => {
        if (!reducedMotion) scale.value = withSpring(1, { damping: 18, stiffness: 260 });
      }}
      accessibilityRole="button"
      accessibilityState={{ selected: active }}
    >
      <Animated.View style={[styles.card, active && styles.cardActive, animatedStyle]}>
        <Text style={styles.title}>
          Mode {mode.id}: {mode.name}
        </Text>
        <Text style={styles.desc}>{mode.description}</Text>
      </Animated.View>
    </Pressable>
  );
}

const styles = StyleSheet.create({
  card: {
    backgroundColor: MOBILE_TOKENS.bgSurface,
    borderColor: MOBILE_TOKENS.borderSubtle,
    borderWidth: 1,
    borderRadius: 14,
    padding: 16,
    marginBottom: 12
  },
  cardActive: {
    borderColor: MOBILE_TOKENS.accentCyan
  },
  title: {
    color: MOBILE_TOKENS.textPrimary,
    fontSize: 16,
    fontWeight: '600',
    marginBottom: 4
  },
  desc: {
    color: MOBILE_TOKENS.textSecondary,
    fontSize: 13
  }
});
