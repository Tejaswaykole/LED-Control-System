import {
  AMBIENT_THEMES,
  GAME_ANIMATIONS,
  type DeviceState,
  type LightingModeId,
  type PartialDevicePatch,
  type SubEffectItem
} from '@shared/index';
import SpotlightCard from '../components/react-bits/SpotlightCard/SpotlightCard';

interface GalleryPageProps {
  state: DeviceState;
  reducedMotion: boolean;
  onUpdate: (patch: PartialDevicePatch) => Promise<void>;
}

function renderCatalogGrid(
  title: string,
  modeId: LightingModeId,
  items: readonly SubEffectItem[],
  state: DeviceState,
  reducedMotion: boolean,
  onUpdate: (patch: PartialDevicePatch) => Promise<void>
) {
  return (
    <section className="surface-panel">
      <h2 className="section-heading">{title}</h2>
      <div
        style={{
          display: 'grid',
          gridTemplateColumns: 'repeat(auto-fill, minmax(180px, 1fr))',
          gap: '12px'
        }}
      >
        {items.map((item) => {
          const isSelected = state.mode === modeId && state.subEffectId === item.id;
          return (
            <SpotlightCard
              key={`${modeId}-${item.id}`}
              className="mode-card"
              data-active={isSelected}
              spotlightColor="rgba(129, 140, 248, 0.22)"
              intensity={reducedMotion ? 0 : 0.8}
              role="button"
              tabIndex={0}
              aria-pressed={isSelected}
              onClick={() => onUpdate({ mode: modeId, subEffectId: item.id, power: true })}
              onKeyDown={(e) => {
                if (e.key === 'Enter' || e.key === ' ') {
                  e.preventDefault();
                  onUpdate({ mode: modeId, subEffectId: item.id, power: true });
                }
              }}
            >
              <div
                style={{
                  height: '8px',
                  borderRadius: '999px',
                  marginBottom: '10px',
                  background: `linear-gradient(90deg, ${item.previewColors[0]}, ${item.previewColors[1]})`
                }}
              />
              <div style={{ fontWeight: 600, fontSize: '0.9rem' }}>
                #{item.id} {item.name}
              </div>
            </SpotlightCard>
          );
        })}
      </div>
    </section>
  );
}

export function GalleryPage({ state, reducedMotion, onUpdate }: GalleryPageProps) {
  return (
    <div className="page-reveal" style={{ display: 'flex', flexDirection: 'column', gap: '24px' }}>
      {renderCatalogGrid(
        'Mode 3: Ten Game-Inspired Animations (10)',
        3,
        GAME_ANIMATIONS,
        state,
        reducedMotion,
        onUpdate
      )}
      {renderCatalogGrid(
        'Mode 5: Thirty Ambient Color Themes (30)',
        5,
        AMBIENT_THEMES,
        state,
        reducedMotion,
        onUpdate
      )}
    </div>
  );
}
