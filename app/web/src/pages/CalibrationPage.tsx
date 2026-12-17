import { useState } from 'react';
import {
  TOTAL_PERIMETER_PIXELS,
  validateCalibration,
  type DeviceState,
  type PartialDevicePatch,
  type PerimeterCalibration,
  type PerimeterDirection
} from '@shared/index';
import SpecularButton from '../components/react-bits/SpecularButton/SpecularButton';

interface CalibrationPageProps {
  state: DeviceState;
  onUpdate: (patch: PartialDevicePatch) => Promise<void>;
}

export function CalibrationPage({ state, onUpdate }: CalibrationPageProps) {
  const [draft, setDraft] = useState<PerimeterCalibration>(state.calibration);
  const check = validateCalibration(draft);

  const updateEdge = (index: 0 | 1 | 2 | 3, value: number) => {
    const nextEdges: [number, number, number, number] = [...draft.edgeLengths];
    nextEdges[index] = Math.max(1, Math.min(92, value || 1));
    setDraft({ ...draft, edgeLengths: nextEdges });
  };

  return (
    <div className="page-reveal" style={{ display: 'flex', flexDirection: 'column', gap: '24px' }}>
      <section className="surface-panel">
        <h2 className="section-heading">92-Pixel Square Perimeter Calibration</h2>
        <p style={{ margin: 0, color: 'var(--text-secondary)', fontSize: '0.9rem' }}>
          Align the physical corner index, wiring direction, and edge pixel distribution for
          spatial modes (Modes 2, 3, and 6). Total pixels must equal {TOTAL_PERIMETER_PIXELS}.
        </p>

        <div className="panel-grid" style={{ marginTop: '8px' }}>
          <label className="slider-row">
            <span className="slider-label">Starting Corner (0–3)</span>
            <select
              value={draft.startCorner}
              onChange={(e) =>
                setDraft({ ...draft, startCorner: Number(e.target.value) as 0 | 1 | 2 | 3 })
              }
              style={{
                padding: '8px 10px',
                borderRadius: '8px',
                background: 'var(--bg-elevated)',
                color: 'var(--text-primary)',
                border: '1px solid var(--border-subtle)'
              }}
            >
              <option value={0}>Corner 0 (Top-Left)</option>
              <option value={1}>Corner 1 (Top-Right)</option>
              <option value={2}>Corner 2 (Bottom-Right)</option>
              <option value={3}>Corner 3 (Bottom-Left)</option>
            </select>
          </label>

          <label className="slider-row">
            <span className="slider-label">Wiring Direction</span>
            <select
              value={draft.direction}
              onChange={(e) =>
                setDraft({ ...draft, direction: e.target.value as PerimeterDirection })
              }
              style={{
                padding: '8px 10px',
                borderRadius: '8px',
                background: 'var(--bg-elevated)',
                color: 'var(--text-primary)',
                border: '1px solid var(--border-subtle)'
              }}
            >
              <option value="cw">Clockwise (CW)</option>
              <option value="ccw">Counter-Clockwise (CCW)</option>
            </select>
          </label>

          <label className="slider-row">
            <span className="slider-label">
              <span>Pixel Offset</span>
              <span>{draft.pixelOffset}</span>
            </span>
            <input
              className="range-input"
              type="range"
              min={0}
              max={91}
              value={draft.pixelOffset}
              onChange={(e) => setDraft({ ...draft, pixelOffset: Number(e.target.value) })}
            />
          </label>
        </div>

        <div className="panel-grid">
          {(['Top', 'Right', 'Bottom', 'Left'] as const).map((label, idx) => (
            <label key={label} className="slider-row">
              <span className="slider-label">{label} Edge Pixels</span>
              <input
                type="number"
                min={1}
                max={92}
                value={draft.edgeLengths[idx]}
                onChange={(e) => updateEdge(idx as 0 | 1 | 2 | 3, Number(e.target.value))}
                style={{
                  padding: '8px 10px',
                  borderRadius: '8px',
                  background: 'var(--bg-elevated)',
                  color: 'var(--text-primary)',
                  border: '1px solid var(--border-subtle)'
                }}
              />
            </label>
          ))}
        </div>

        <div style={{ display: 'flex', alignItems: 'center', justifyContent: 'space-between', gap: '12px' }}>
          <span
            style={{
              fontSize: '0.85rem',
              color: check.valid ? 'var(--accent-emerald)' : 'var(--accent-rose)'
            }}
          >
            {check.valid
              ? `Valid 92-pixel perimeter (${draft.edgeLengths.join(' + ')} = 92)`
              : check.error}
          </span>
          <SpecularButton
            size="sm"
            tint="#38bdf8"
            disabled={!check.valid}
            onClick={() => onUpdate({ calibration: draft })}
          >
            Save Calibration
          </SpecularButton>
        </div>
      </section>
    </div>
  );
}
