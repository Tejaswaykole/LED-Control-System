import { useState } from 'react';
import LatticeLoader from './components/react-bits/LatticeLoader/LatticeLoader';
import PillNav, { type PillNavItem } from './components/react-bits/PillNav/PillNav';
import { useLedController } from './hooks/useLedController';
import { useReducedMotion } from './hooks/useReducedMotion';
import { CalibrationPage } from './pages/CalibrationPage';
import { DashboardPage } from './pages/DashboardPage';
import { GalleryPage } from './pages/GalleryPage';
import { MusicStudioPage } from './pages/MusicStudioPage';

type TabKey = '#dashboard' | '#gallery' | '#calibration' | '#music';

const NAV_ITEMS: PillNavItem[] = [
  { label: 'Dashboard', href: '#dashboard' },
  { label: 'Themes & Games', href: '#gallery' },
  { label: '92px Calibration', href: '#calibration' },
  { label: 'Music Studio', href: '#music' }
];

export function App() {
  const [activeTab, setActiveTab] = useState<TabKey>('#dashboard');
  const reducedMotion = useReducedMotion();
  const {
    state,
    syncing,
    transportKind,
    mode,
    setMode,
    deviceHost,
    saveDeviceHost,
    localToken,
    setLocalToken,
    connectionStatus,
    error,
    updateState,
    simulateTouch
  } = useLedController();

  return (
    <div className="app-shell">
      <header className="app-header">
        <PillNav
          logo={<span style={{ fontWeight: 700, fontSize: '0.8rem', color: '#38bdf8' }}>LED</span>}
          items={NAV_ITEMS}
          activeHref={activeTab}
          theme="dark"
          size="sm"
          highlightColor="#38bdf8"
          highlightTextColor="#070b12"
          onItemClick={(item, _idx, e) => {
            e.preventDefault();
            if (item.href) setActiveTab(item.href as TabKey);
          }}
        />
        <div className="status-bar" style={{ flexWrap: 'wrap' }}>
          <select
            aria-label="Transport mode"
            value={mode}
            onChange={(e) => setMode(e.target.value as 'mock' | 'local')}
            style={{
              padding: '4px 8px',
              borderRadius: '8px',
              background: 'var(--bg-surface)',
              color: 'var(--text-primary)',
              border: '1px solid var(--border-subtle)',
              fontSize: '0.78rem'
            }}
          >
            <option value="mock">Mock Device</option>
            <option value="local">Local ESP32</option>
          </select>

          {mode === 'local' && (
            <>
              <input
                aria-label="ESP32 host or IP"
                type="text"
                value={deviceHost}
                onChange={(e) => saveDeviceHost(e.target.value)}
                placeholder="led-control.local or IP"
                style={{
                  padding: '4px 8px',
                  borderRadius: '8px',
                  background: 'var(--bg-surface)',
                  color: 'var(--text-primary)',
                  border: '1px solid var(--border-subtle)',
                  fontSize: '0.78rem',
                  width: '150px'
                }}
              />
              <input
                aria-label="Local device token"
                type="password"
                value={localToken}
                onChange={(e) => setLocalToken(e.target.value)}
                placeholder="Token (optional)"
                style={{
                  padding: '4px 8px',
                  borderRadius: '8px',
                  background: 'var(--bg-surface)',
                  color: 'var(--text-primary)',
                  border: '1px solid var(--border-subtle)',
                  fontSize: '0.78rem',
                  width: '115px'
                }}
              />
            </>
          )}

          <span className="status-badge">
            {transportKind.toUpperCase()} · {connectionStatus.toUpperCase()}
          </span>
          <LatticeLoader
            status={error ? 'error' : syncing ? 'working' : 'done'}
            label="Syncing"
            doneLabel="Synced"
            errorLabel="Offline"
            grid={3}
            cellSize={5}
            gap={2}
            color="#38bdf8"
            doneColor="#34d399"
          />
        </div>
      </header>

      {error && (
        <div
          role="alert"
          className="surface-panel"
          style={{ borderColor: 'var(--accent-rose)', color: 'var(--accent-rose)', fontSize: '0.85rem' }}
        >
          Local ESP32 connection notice ({deviceHost}): {error}
        </div>
      )}

      <main>
        {!state ? (
          <div className="surface-panel" style={{ alignItems: 'center', padding: '48px' }}>
            <LatticeLoader status="working" label="Loading controller state..." />
          </div>
        ) : (
          <>
            {activeTab === '#dashboard' && (
              <DashboardPage
                state={state}
                reducedMotion={reducedMotion}
                onUpdate={updateState}
                onSimulateTouch={simulateTouch}
              />
            )}
            {activeTab === '#gallery' && (
              <GalleryPage
                state={state}
                reducedMotion={reducedMotion}
                onUpdate={updateState}
              />
            )}
            {activeTab === '#calibration' && (
              <CalibrationPage state={state} onUpdate={updateState} />
            )}
            {activeTab === '#music' && (
              <MusicStudioPage
                state={state}
                reducedMotion={reducedMotion}
                onUpdate={updateState}
              />
            )}
          </>
        )}
      </main>
    </div>
  );
}

export default App;
