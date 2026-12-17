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
  const { state, syncing, transportKind, updateState, simulateTouch } = useLedController();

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
        <div className="status-bar">
          <span className="status-badge">Transport: {transportKind.toUpperCase()}</span>
          <LatticeLoader
            status={syncing ? 'working' : 'done'}
            label="Syncing"
            doneLabel="Synced"
            grid={3}
            cellSize={5}
            gap={2}
            color="#38bdf8"
            doneColor="#34d399"
          />
        </div>
      </header>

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
