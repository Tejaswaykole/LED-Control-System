# Mobile Application (`app/mobile/`)

> **Phase 2 Scaffold** — React Native + TypeScript + `react-native-reanimated`

## Architecture & Native Animation Strategy
- Consumes the exact same shared contracts, mode catalog, validation, and `TransportAdapter` in `../shared/` as the Web app.
- **Does NOT use React Bits** (web-only DOM/CSS components). Instead, implements compatible native equivalents using `react-native-reanimated` (`ReanimatedModeCard`, `ReanimatedPowerButton`) with `useReducedMotion()` support.
- Focuses on on-the-go control, LAN discovery, offline control, and **ESP32 SoftAP fallback** onboarding (wired in Phase 5).
