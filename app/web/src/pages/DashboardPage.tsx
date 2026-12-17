import {
  LIGHTING_MODES,
  getSubEffectsForMode,
  type DeviceState,
  type LightingModeId,
  type PartialDevicePatch
} from '@shared/index';
import GradientText from '../components/react-bits/GradientText/GradientText';
import SoftAurora from '../components/react-bits/SoftAurora/SoftAurora';
import SpecularButton from '../components/react-bits/SpecularButton/SpecularButton';
import SpotlightCard from '../components/react-bits/SpotlightCard/SpotlightCard';

interface DashboardPageProps {
  state: DeviceState;
  reducedMotion: boolean;
  onUpdate: (patch: PartialDevicePatch) => Promise<void>;
  onSimulateTouch: () => Promise<void>;
}

function rgbToHex(r: number, g: number, b: number): string {
  return (
    '#' +
    [r, g, b]
      .map((n) => Math.max(0, Math.min(255, n)).toString(16).padStart(2, '0'))
      .join('')
  );
}

function hexToRgb(hex: string): { r: number; g: number; b: number } {
  const clean = hex.replace('#', '');
  return {
    r: parseInt(clean.slice(0, 2), 16) || 0,
    g: parseInt(clean.slice(2, 4), 16) || 0,
    b: parseInt(clean.slice(4, 6), 16) || 0
  };
}

export function DashboardPage({
  state,
  reducedMotion,
  onUpdate,
  onSimulateTouch
}: DashboardPageProps) {
  const activeMode = LIGHTING_MODES.find((m) => m.id === state.mode) ?? LIGHTING_MODES[0];
  const subEffects = getSubEffectsForMode(state.mode);
  const activeSubEffect = subEffects.find((e) => e.id === state.subEffectId) ?? subEffects[0];

  return (
    <div className="page-reveal" style={{ display: 'flex', flexDirection: 'column', gap: '24px' }}>
      <section className="hero-card" aria-label="Active controller overview">
        {!reducedMotion && state.power && (
          <div className="hero-backdrop" aria-hidden="true">
            <SoftAurora speed={0.35} color1="#0ea5e9" color2="#6366f1" brightness={0.7} />
          </div>
        )}
        <div className="hero-content">
          <h1 className="hero-title">
            <GradientText
              colors={['#38bdf8', '#818cf8', '#34d399']}
              animationSpeed={reducedMotion ? 0 : 8}
            >
              {activeMode.name}
            </GradientText>
          </h1>
          <p className="hero-subtitle">
            {state.power ? 'Output Active' : 'Standby'} · Effect #{activeSubEffect?.id}:{' '}
            {activeSubEffect?.name} · 92-px Square Perimeter · Last input:{' '}
            <strong>{state.lastInputSource}</strong>
          </p>
        </div>

        <div className="hero-actions">
          <SpecularButton
            size="md"
            tint={state.power ? '#34d399' : '#fb7185'}
            onClick={() => onUpdate({ power: !state.power })}
          >
            {state.power ? 'Power: ON' : 'Power: OFF'}
          </SpecularButton>
          <SpecularButton size="sm" tint="#38bdf8" onClick={onSimulateTouch}>
            Simulate Touch Switch
          </SpecularButton>
        </div>
      </section>

      <section className="panel-grid" aria-label="Quick lighting parameters">
        <div className="surface-panel">
          <h2 className="section-heading">Output &amp; Timing</h2>
          <label className="slider-row">
            <span className="slider-label">
              <span>Brightness</span>
              <span>{Math.round((state.brightness / 255) * 100)}%</span>
            </span>
            <input
              className="range-input"
              type="range"
              min={0}
              max={255}
              value={state.brightness}
              onChange={(e) => onUpdate({ brightness: Number(e.target.value) })}
            />
          </label>

          {activeMode.supportsSpeed && (
            <label className="slider-row">
              <span className="slider-label">
                <span>Animation Speed</span>
                <span>{state.speed}</span>
              </span>
              <input
                className="range-input"
                type="range"
                min={0}
                max={255}
                value={state.speed}
                onChange={(e) => onUpdate({ speed: Number(e.target.value) })}
              />
            </label>
          )}
        </div>

        <div className="surface-panel">
          <h2 className="section-heading">Primary Color</h2>
          <div style={{ display: 'flex', alignItems: 'center', gap: '16px' }}>
            <input
              aria-label="Primary RGB color"
              type="color"
              value={rgbToHex(state.color.r, state.color.g, state.color.b)}
              disabled={!activeMode.supportsColor}
              onChange={(e) => onUpdate({ color: hexToRgb(e.target.value) })}
              style={{
                width: '56px',
                height: '40px',
                border: '1px solid var(--border-subtle)',
                borderRadius: '8px',
                background: 'transparent',
                cursor: activeMode.supportsColor ? 'pointer' : 'not-allowed'
              }}
            />
            <span style={{ color: 'var(--text-secondary)', fontSize: '0.88rem' }}>
              {activeMode.supportsColor
                ? `RGB(${state.color.r}, ${state.color.g}, ${state.color.b})`
                : 'Palette managed by selected theme/animation'}
            </span>
          </div>
        </div>
      </section>

      <section aria-label="Six lighting modes">
        <h2 className="section-heading" style={{ marginBottom: '12px' }}>
          Lighting Modes (1–6)
        </h2>
        <div className="panel-grid">
          {LIGHTING_MODES.map((mode) => {
            const isActive = state.mode === mode.id;
            return (
              <SpotlightCard
                key={mode.id}
                className="mode-card"
                data-active={isActive}
                spotlightColor="rgba(56, 189, 248, 0.22)"
                intensity={reducedMotion ? 0 : 0.9}
                role="button"
                tabIndex={0}
                aria-pressed={isActive}
                onClick={() => onUpdate({ mode: mode.id as LightingModeId, power: true })}
                onKeyDown={(e) => {
                  if (e.key === 'Enter' || e.key === ' ') {
                    e.preventDefault();
                    onUpdate({ mode: mode.id as LightingModeId, power: true });
                  }
                }}
              >
                <h3 className="mode-card-title">
                  Mode {mode.id}: {mode.name}
                </h3>
                <p className="mode-card-desc">{mode.description}</p>
                <span className="mode-meta">
                  {mode.subEffectCount} presets {mode.perimeterAware ? '· 92-px mapped' : ''}
                </span>
              </SpotlightCard>
            );
          })}
        </div>
      </section>
    </div>
  );
}
