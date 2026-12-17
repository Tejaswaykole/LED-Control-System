import {
  MUSIC_REACTIVE_EFFECTS,
  type DeviceState,
  type PartialDevicePatch
} from '@shared/index';
import SpecularButton from '../components/react-bits/SpecularButton/SpecularButton';
import SpotlightCard from '../components/react-bits/SpotlightCard/SpotlightCard';
import Waves from '../components/react-bits/Waves/Waves';

interface MusicStudioPageProps {
  state: DeviceState;
  reducedMotion: boolean;
  onUpdate: (patch: PartialDevicePatch) => Promise<void>;
}

export function MusicStudioPage({ state, reducedMotion, onUpdate }: MusicStudioPageProps) {
  const { autoCycle, cycleIntervalSec, sensitivity } = state.musicReactive;

  return (
    <div className="page-reveal" style={{ display: 'flex', flexDirection: 'column', gap: '24px' }}>
      <section className="surface-panel" style={{ position: 'relative', overflow: 'hidden' }}>
        <div
          style={{
            position: 'relative',
            height: '140px',
            borderRadius: '12px',
            overflow: 'hidden',
            border: '1px solid var(--border-subtle)',
            background: '#05080f'
          }}
        >
          <Waves
            lineColor="rgba(56, 189, 248, 0.5)"
            accentColor="rgba(129, 140, 248, 0.7)"
            amplitude={reducedMotion ? 0 : 0.6 + (sensitivity / 255) * 0.8}
            speed={reducedMotion ? 0 : 0.8}
            paused={reducedMotion}
          />
          <div
            style={{
              position: 'relative',
              zIndex: 1,
              padding: '16px',
              display: 'flex',
              justifyContent: 'space-between',
              alignItems: 'center'
            }}
          >
            <div>
              <h2 className="section-heading">Mode 6: KY-037 Music Reactive Studio</h2>
              <p style={{ margin: '4px 0 0', color: 'var(--text-secondary)', fontSize: '0.85rem' }}>
                {autoCycle
                  ? `Automatic Cycling enabled (every ${cycleIntervalSec}s)`
                  : 'Manual Effect Selection active'}
              </p>
            </div>
            <SpecularButton
              size="sm"
              tint={state.mode === 6 ? '#34d399' : '#38bdf8'}
              onClick={() => onUpdate({ mode: 6, power: true })}
            >
              {state.mode === 6 ? 'Music Mode Active' : 'Activate Music Mode'}
            </SpecularButton>
          </div>
        </div>

        <div className="panel-grid">
          <div className="surface-panel">
            <label style={{ display: 'flex', alignItems: 'center', gap: '10px', cursor: 'pointer' }}>
              <input
                type="checkbox"
                checked={autoCycle}
                onChange={(e) =>
                  onUpdate({
                    mode: 6,
                    musicReactive: { autoCycle: e.target.checked }
                  })
                }
              />
              <span>Automatic Effect Cycling</span>
            </label>

            {autoCycle && (
              <label className="slider-row">
                <span className="slider-label">
                  <span>Cycle Interval</span>
                  <span>{cycleIntervalSec}s</span>
                </span>
                <input
                  className="range-input"
                  type="range"
                  min={5}
                  max={120}
                  value={cycleIntervalSec}
                  onChange={(e) =>
                    onUpdate({
                      mode: 6,
                      musicReactive: { cycleIntervalSec: Number(e.target.value) }
                    })
                  }
                />
              </label>
            )}
          </div>

          <div className="surface-panel">
            <label className="slider-row">
              <span className="slider-label">
                <span>KY-037 Microphone Sensitivity</span>
                <span>{sensitivity}</span>
              </span>
              <input
                className="range-input"
                type="range"
                min={0}
                max={255}
                value={sensitivity}
                onChange={(e) =>
                  onUpdate({
                    mode: 6,
                    musicReactive: { sensitivity: Number(e.target.value) }
                  })
                }
              />
            </label>
          </div>
        </div>
      </section>

      <section className="surface-panel">
        <h3 className="section-heading">Manual Reactive Effect Selection</h3>
        <div className="panel-grid">
          {MUSIC_REACTIVE_EFFECTS.map((effect) => {
            const active = state.mode === 6 && state.subEffectId === effect.id;
            return (
              <SpotlightCard
                key={effect.id}
                className="mode-card"
                data-active={active}
                spotlightColor="rgba(52, 211, 153, 0.22)"
                intensity={reducedMotion ? 0 : 0.85}
                role="button"
                tabIndex={0}
                aria-pressed={active}
                onClick={() =>
                  onUpdate({
                    mode: 6,
                    subEffectId: effect.id,
                    power: true,
                    musicReactive: { autoCycle: false }
                  })
                }
                onKeyDown={(e) => {
                  if (e.key === 'Enter' || e.key === ' ') {
                    e.preventDefault();
                    onUpdate({
                      mode: 6,
                      subEffectId: effect.id,
                      power: true,
                      musicReactive: { autoCycle: false }
                    });
                  }
                }}
              >
                <div style={{ fontWeight: 600 }}>
                  #{effect.id} {effect.name}
                </div>
                <span className="mode-meta">
                  {active && !autoCycle ? 'Locked (Manual)' : 'Click to lock manually'}
                </span>
              </SpotlightCard>
            );
          })}
        </div>
      </section>
    </div>
  );
}
