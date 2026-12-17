import { fireEvent, render, screen, waitFor } from '@testing-library/react';
import { describe, expect, it } from 'vitest';
import { App } from './App';

describe('LED Control System Web UI', () => {
  it('renders all 6 lighting modes and supports capacitive touch simulation', async () => {
    render(<App />);

    await waitFor(() => {
      expect(screen.getByText(/Mode 1: RGB Effects/i)).toBeInTheDocument();
    });

    expect(screen.getByText(/Mode 2: Decorative Indoor Light Shows/i)).toBeInTheDocument();
    expect(screen.getByText(/Mode 3: Ten Game-Inspired Animations/i)).toBeInTheDocument();
    expect(screen.getByText(/Mode 4: Twinkle Stars/i)).toBeInTheDocument();
    expect(screen.getByText(/Mode 5: Thirty Ambient Color Themes/i)).toBeInTheDocument();
    expect(screen.getByText(/Mode 6: KY-037 Music Reactive Mode/i)).toBeInTheDocument();

    fireEvent.click(screen.getByRole('button', { name: /Simulate Touch Switch/i }));

    await waitFor(() => {
      expect(screen.getByText(/Last input:/i)).toHaveTextContent('touch');
    });
  });

  it('navigates to Themes & Games, 92px Calibration, and Music Studio', async () => {
    render(<App />);
    await waitFor(() => {
      expect(screen.getByText(/Mode 1: RGB Effects/i)).toBeInTheDocument();
    });

    fireEvent.click(screen.getByRole('button', { name: /Open menu/i }));
    fireEvent.click(screen.getByRole('link', { name: 'Themes & Games' }));
    expect(screen.getByText(/Mode 3: Ten Game-Inspired Animations \(10\)/i)).toBeInTheDocument();
    expect(screen.getByText(/Mode 5: Thirty Ambient Color Themes \(30\)/i)).toBeInTheDocument();

    fireEvent.click(screen.getByRole('button', { name: /Open menu/i }));
    fireEvent.click(screen.getByRole('link', { name: '92px Calibration' }));
    expect(screen.getByText(/92-Pixel Square Perimeter Calibration/i)).toBeInTheDocument();

    fireEvent.click(screen.getByRole('button', { name: /Open menu/i }));
    fireEvent.click(screen.getByRole('link', { name: 'Music Studio' }));
    expect(screen.getByText(/Mode 6: KY-037 Music Reactive Studio/i)).toBeInTheDocument();
  });
});
