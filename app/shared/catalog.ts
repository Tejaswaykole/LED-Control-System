import type { LightingModeDefinition, LightingModeId, SubEffectItem } from './types';

export const TOTAL_PERIMETER_PIXELS = 92 as const;

export const LIGHTING_MODES: readonly LightingModeDefinition[] = [
  {
    id: 1,
    name: 'RGB Effects',
    shortLabel: 'RGB',
    description: 'Classic multi-color gradients, sweeps, and spectrum transitions.',
    subEffectCount: 8,
    supportsColor: true,
    supportsSpeed: true,
    perimeterAware: false
  },
  {
    id: 2,
    name: 'Decorative Indoor Light Shows',
    shortLabel: 'Shows',
    description: 'Choreographed room-accent shows mapped across the 92-pixel perimeter.',
    subEffectCount: 10,
    supportsColor: true,
    supportsSpeed: true,
    perimeterAware: true
  },
  {
    id: 3,
    name: 'Ten Game-Inspired Animations',
    shortLabel: 'Games',
    description: '10 dynamic arcade and game-inspired animations around the square frame.',
    subEffectCount: 10,
    supportsColor: false,
    supportsSpeed: true,
    perimeterAware: true
  },
  {
    id: 4,
    name: 'Twinkle Stars',
    shortLabel: 'Twinkle',
    description: 'Soft starfield sparkles with adjustable density and decay.',
    subEffectCount: 4,
    supportsColor: true,
    supportsSpeed: true,
    perimeterAware: false
  },
  {
    id: 5,
    name: 'Thirty Ambient Color Themes',
    shortLabel: 'Themes',
    description: '30 curated ambient color palettes for focus, cinema, and relaxation.',
    subEffectCount: 30,
    supportsColor: false,
    supportsSpeed: true,
    perimeterAware: true
  },
  {
    id: 6,
    name: 'KY-037 Music Reactive Mode',
    shortLabel: 'Music',
    description: 'Real-time audio reactivity with auto-cycling or manual effect selection.',
    subEffectCount: 4,
    supportsColor: true,
    supportsSpeed: false,
    perimeterAware: true
  }
] as const;

export const RGB_EFFECTS: readonly SubEffectItem[] = [
  { id: 1, name: 'Rainbow Cycle', previewColors: ['#ff3b6b', '#00d4ff'] },
  { id: 2, name: 'Rainbow Wave', previewColors: ['#38bdf8', '#0ea5e9'] },
  { id: 3, name: 'Color Gradient', previewColors: ['#f97316', '#ec4899'] },
  { id: 4, name: 'Color Chase', previewColors: ['#22c55e', '#3b82f6'] },
  { id: 5, name: 'Running Colors', previewColors: ['#a855f7', '#06b6d4'] },
  { id: 6, name: 'Smooth Color Transition', previewColors: ['#f43f5e', '#eab308'] },
  { id: 7, name: 'Flowing Wave', previewColors: ['#14b8a6', '#6366f1'] },
  { id: 8, name: 'Multi-Color Animation', previewColors: ['#ec4899', '#f59e0b'] }
];

export const INDOOR_SHOWS: readonly SubEffectItem[] = [
  { id: 1, name: 'Warm Sunset', previewColors: ['#fb923c', '#facc15'] },
  { id: 2, name: 'Ocean Calm', previewColors: ['#38bdf8', '#818cf8'] },
  { id: 3, name: 'Northern Glow', previewColors: ['#10b981', '#2dd4bf'] },
  { id: 4, name: 'Fireplace Glow', previewColors: ['#ea580c', '#fbbf24'] },
  { id: 5, name: 'Aurora Flow', previewColors: ['#34d399', '#a855f7'] },
  { id: 6, name: 'Moonlight', previewColors: ['#94a3b8', '#cbd5e1'] },
  { id: 7, name: 'Soft Candle', previewColors: ['#fbbf24', '#fef3c7'] },
  { id: 8, name: 'Dreamy Purple', previewColors: ['#a855f7', '#ec4899'] },
  { id: 9, name: 'Forest Atmosphere', previewColors: ['#22c55e', '#14532d'] },
  { id: 10, name: 'Evening Breeze', previewColors: ['#38bdf8', '#fdba74'] }
];

export const GAME_ANIMATIONS: readonly SubEffectItem[] = [
  { id: 1, name: 'Arcade Chase', previewColors: ['#ef4444', '#facc15'] },
  { id: 2, name: 'Cyber Runner', previewColors: ['#06b6d4', '#ec4899'] },
  { id: 3, name: 'Pixel Pong', previewColors: ['#22c55e', '#f8fafc'] },
  { id: 4, name: 'Portal Ring', previewColors: ['#3b82f6', '#f97316'] },
  { id: 5, name: 'Boss Phase', previewColors: ['#dc2626', '#7c3aed'] },
  { id: 6, name: 'Shield Recharge', previewColors: ['#0ea5e9', '#a5f3fc'] },
  { id: 7, name: 'Warp Speed', previewColors: ['#818cf8', '#e0e7ff'] },
  { id: 8, name: 'Combo Streak', previewColors: ['#f59e0b', '#10b981'] },
  { id: 9, name: 'Stealth Radar', previewColors: ['#16a34a', '#052e16'] },
  { id: 10, name: 'Victory Flare', previewColors: ['#eab308', '#fde047'] }
];

export const TWINKLE_STYLES: readonly SubEffectItem[] = [
  { id: 1, name: 'Warm Starlight', previewColors: ['#fef3c7', '#f59e0b'] },
  { id: 2, name: 'Arctic Spark', previewColors: ['#e0f2fe', '#38bdf8'] },
  { id: 3, name: 'Nebula Dust', previewColors: ['#f3e8ff', '#a855f7'] },
  { id: 4, name: 'Firefly Drift', previewColors: ['#dcfce7', '#84cc16'] }
];

export const AMBIENT_THEMES: readonly SubEffectItem[] = [
  { id: 1, name: 'Nordic Dawn', previewColors: ['#38bdf8', '#fde68a'] },
  { id: 2, name: 'Kyoto Lantern', previewColors: ['#f97316', '#fef08a'] },
  { id: 3, name: 'Deep Ocean', previewColors: ['#0284c7', '#0f172a'] },
  { id: 4, name: 'Moss & Mist', previewColors: ['#10b981', '#064e3b'] },
  { id: 5, name: 'Sunset Ember', previewColors: ['#fb7185', '#f59e0b'] },
  { id: 6, name: 'Midnight Indigo', previewColors: ['#4f46e5', '#1e1b4b'] },
  { id: 7, name: 'Warm Tungsten', previewColors: ['#fbbf24', '#78350f'] },
  { id: 8, name: 'Arctic Aurora', previewColors: ['#2dd4bf', '#6366f1'] },
  { id: 9, name: 'Rose Quartz', previewColors: ['#f472b6', '#fbcfe8'] },
  { id: 10, name: 'Espresso Velvet', previewColors: ['#b45309', '#451a03'] },
  { id: 11, name: 'Cyber Mint', previewColors: ['#34d399', '#06b6d4'] },
  { id: 12, name: 'Lavender Dusk', previewColors: ['#c084fc', '#4c1d95'] },
  { id: 13, name: 'Copper Canyon', previewColors: ['#ea580c', '#9a3412'] },
  { id: 14, name: 'Moonlit Slate', previewColors: ['#94a3b8', '#1e293b'] },
  { id: 15, name: 'Matcha Zen', previewColors: ['#84cc16', '#3f6212'] },
  { id: 16, name: 'Sakura Breeze', previewColors: ['#fda4af', '#f43f5e'] },
  { id: 17, name: 'Volcanic Glow', previewColors: ['#ef4444', '#7f1d1d'] },
  { id: 18, name: 'Glacier Ice', previewColors: ['#bae6fd', '#0369a1'] },
  { id: 19, name: 'Golden Hour', previewColors: ['#facc15', '#ea580c'] },
  { id: 20, name: 'Cobalt Studio', previewColors: ['#2563eb', '#1e3a8a'] },
  { id: 21, name: 'Sage Whisper', previewColors: ['#6ee7b7', '#047857'] },
  { id: 22, name: 'Plum Nocturne', previewColors: ['#a21caf', '#3b0764'] },
  { id: 23, name: 'Sandstone Calm', previewColors: ['#fde68a', '#b45309'] },
  { id: 24, name: 'Electric Teal', previewColors: ['#14b8a6', '#0f766e'] },
  { id: 25, name: 'Crimson Velvet', previewColors: ['#be123c', '#4c0519'] },
  { id: 26, name: 'Starlight Ivory', previewColors: ['#fef9c3', '#a16207'] },
  { id: 27, name: 'Pacific Fog', previewColors: ['#67e8f9', '#164e63'] },
  { id: 28, name: 'Orchid Bloom', previewColors: ['#e879f9', '#86198f'] },
  { id: 29, name: 'Forest Canopy', previewColors: ['#22c55e', '#14532d'] },
  { id: 30, name: 'Obsidian Halo', previewColors: ['#60a5fa', '#09090b'] }
];

export const MUSIC_REACTIVE_EFFECTS: readonly SubEffectItem[] = [
  { id: 1, name: 'VU Meter', previewColors: ['#06b6d4', '#3b82f6'] },
  { id: 2, name: 'Sound Wave', previewColors: ['#22c55e', '#38bdf8'] },
  { id: 3, name: 'Approximate Beat Pulse', previewColors: ['#f97316', '#ec4899'] },
  { id: 4, name: 'Ambient Audio', previewColors: ['#a855f7', '#eab308'] }
];

export function getSubEffectsForMode(mode: LightingModeId): readonly SubEffectItem[] {
  switch (mode) {
    case 1:
      return RGB_EFFECTS;
    case 2:
      return INDOOR_SHOWS;
    case 3:
      return GAME_ANIMATIONS;
    case 4:
      return TWINKLE_STYLES;
    case 5:
      return AMBIENT_THEMES;
    case 6:
      return MUSIC_REACTIVE_EFFECTS;
  }
}
