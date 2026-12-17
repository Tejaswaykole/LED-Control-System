import React from 'react';
import { Pressable, StyleSheet, Text } from 'react-native';
import Animated, {
  useAnimatedStyle,
  useReducedMotion,
  useSharedValue,
  withTiming
} from 'react-native-reanimated';
import { MOBILE_TOKENS } from '../theme/tokens';

interface ReanimatedPowerButtonProps {
  power: boolean;
  onToggle: () => void;
}

export function ReanimatedPowerButton({ power, onToggle }: ReanimatedPowerButtonProps) {
  const reducedMotion = useReducedMotion();
  const opacity = useSharedValue(1);

  const animatedStyle = useAnimatedStyle(() => ({
    opacity: opacity.value
  }));

  return (
    <Pressable
      onPress={onToggle}
      onPressIn={() => {
        if (!reducedMotion) opacity.value = withTiming(0.75, { duration: 100 });
      }}
      onPressOut={() => {
        if (!reducedMotion) opacity.value = withTiming(1, { duration: 150 });
      }}
      accessibilityRole="button"
    >
      <Animated.View
        style={[
          styles.button,
          { borderColor: power ? MOBILE_TOKENS.accentEmerald : MOBILE_TOKENS.accentRose },
          animatedStyle
        ]}
      >
        <Text style={styles.label}>{power ? 'Power: ON' : 'Power: OFF'}</Text>
      </Animated.View>
    </Pressable>
  );
}

const styles = StyleSheet.create({
  button: {
    backgroundColor: MOBILE_TOKENS.bgElevated,
    borderWidth: 1,
    borderRadius: 999,
    paddingVertical: 12,
    paddingHorizontal: 20,
    alignItems: 'center'
  },
  label: {
    color: MOBILE_TOKENS.textPrimary,
    fontWeight: '600',
    fontSize: 15
  }
});
