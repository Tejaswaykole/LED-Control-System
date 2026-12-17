# Hardware Validation & Safe Bring-Up Guide (Phase 3)

> **Status:** Required before energizing physical hardware.  
> **Target Controller:** ESP32 DevKit V1 (`ESP32-WROOM-32`)  
> **LED Layout:** 92 individually addressable RGB pixels in a square perimeter (reference start: LED 7 near middle of top edge).

---

## 1. Required Component Identification
Before connecting power or uploading live output tests, record the exact physical markings for:
- [ ] **Microcontroller:** ESP32 DevKit V1 (`ESP32-WROOM-32`)
- [ ] **LED Strip Chipset:** *(Unverified — inspect IC markings, e.g., WS2812B, SK6812, WS2811, etc.)*
- [ ] **LED Strip Voltage:** *(Unverified — check copper pad labels: `5V` vs `12V`)*
- [ ] **LED Color Order:** *(Unverified — `GRB`, `RGB`, or `RGBW`)*
- [ ] **Audio Sensor:** KY-037 sound sensor module
- [ ] **Touch Sensor:** Capacitive touch module (record exact model, e.g., TTP223, and output voltage)
- [ ] **External Power Supply:** Regulated DC PSU matching LED strip voltage, rated for worst-case current

---

## 2. Voltage & Power Supply Verification
- **LED Supply Voltage:** Confirm with a multimeter that the PSU output matches the strip's rated voltage (`5.0V` or `12.0V` — **never** connect 12V to a 5V strip or to the ESP32 `3V3`/`VIN` without proper regulation).
- **Power Budget:** 92 RGB LEDs at full white can draw ~4.5–5.5A at 5V (at ~50–60mA/pixel). Do **not** power the 92-pixel strip through the ESP32 USB port.
- **Software Brightness Note:** `BRIGHTNESS_DEFAULT_TARGET = 155/255` is a software scalar only and does **not** guarantee safe optical brightness or electrical current limits.

---

## 3. Common Ground & Data-Line Compatibility
- [ ] **Common Ground:** Connect PSU `GND`, LED strip `GND`, KY-037 `GND`, touch module `GND`, and ESP32 `GND` together.
- [ ] **Data-Line Logic Level:** ESP32 GPIO outputs `3.3V` logic. If the LED strip requires `5V` `DIN` thresholds, use a fast non-inverting level shifter (e.g., `74AHCT125` or `74HCT245`).
- [ ] **Series Resistor:** Place a `330Ω – 470Ω` resistor in series on the LED data line near the strip input to reduce ringing.
- [ ] **Bulk Capacitor:** Place a `470µF – 1000µF` electrolytic capacitor across the LED strip `VCC` and `GND` near the power feed.

---

## 4. Candidate GPIO Assignment Confirmation
These are **candidates** in [hardware_config.h](file:///t:/My%20Projects/Neo%20Pixel/firmware/include/hardware_config.h), **not** confirmed final wiring:

| Signal | Candidate Pin | Notes |
| :--- | :--- | :--- |
| LED Data (`DIN`) | `GPIO18` | **Do NOT assume GPIO16 and GPIO18 are interchangeable.** |
| KY-037 Analog (`AO`) | `GPIO34` | ADC1 input-only pin (max `3.3V`). |
| KY-037 Digital (`DO`) | `GPIO27` | Optional threshold trigger; **not** a substitute for analog sampling. |
| Capacitive Touch (`OUT`) | `GPIO25` | Verify active HIGH/LOW polarity (`TOUCH_ACTIVE_HIGH`). |

---

## 5. Sensor Voltage & Polarity Verification
- **KY-037 Microphone:** Power at `3.3V` (recommended) and measure `AO` with a multimeter during loud sound before connecting to `GPIO34`. **Never exceed `3.3V` on ESP32 ADC pins.**
- **Capacitive Touch Sensor:** Verify `OUT` voltage (`<= 3.3V`) and idle vs. touched state (`HIGH` vs `LOW`) before setting `TOUCH_ACTIVE_HIGH` in `hardware_config.h`.

---

## 6. 92-Pixel Sequential Mapping & Calibration Procedure
Previously discussed estimates (`Top: 15`, `Right: 30`, `Bottom: 15`, `Left: 30`) sum to **90**, leaving **2 unlocated pixels**.
1. Set `LED_HARDWARE_VERIFIED = true` only after completing Sections 1–5.
2. Run the Phase 3 **low-brightness sequential single-pixel test** (`PATTERN_SINGLE_PIXEL_TEST`).
3. Record the physical index (`0–91`) at each corner and confirm the intended starting reference **LED 7** near the middle of the top edge.
4. Update `PixelMapping` calibration in `firmware/src/config/pixel_mapping.cpp` without modifying any lighting effects.

---

## 7. Safe Power-Up Procedure
1. Disconnect LED strip `VCC` and verify ESP32 boots cleanly via USB with Serial Diagnostics at `115200` baud.
2. Confirm `LED_CHIPSET_STATUS`, `LED_VOLTAGE_STATUS`, and `KY037_VOLTAGE_VERIFIED` flags.
3. Connect common `GND`, then data line (with series resistor/level shifter), then external LED PSU.
4. Confirm startup state is **All LEDs OFF** (`BRIGHTNESS_STARTUP = 0`) before running low-brightness validation patterns.

---

## 8. Staged Manual Hardware Test Plan (Phase 7)
1. **Stage 1 — Electrical Inspection:** Verify PSU voltage (`5V` vs `12V`), polarity, common ground, `3.3V->5V` level shifter (series resistor is **not** a level shifter), `330–470Ω` resistor, KY-037 `AO <= 3.3V`, and touch sensor polarity/voltage.
2. **Stage 2 — Basic ESP32 Validation:** Flash firmware, confirm `115200` baud serial diagnostics, verify stable boot and sensor telemetry.
3. **Stage 3 — LED Validation:** Start with limited pixels, verify color order and mapping, gradually validate all **92** pixels; monitor heat/flicker.
4. **Stage 4 — Full Lighting Validation:** Test all 6 modes, smooth transitions, `155/255` default brightness, KY-037 music reactivity, and capacitive touch switching (`1->2->3->4->5->6->1`).
5. **Stage 5 — Network Validation:** Test LAN mDNS/IP, SoftAP fallback (`LED-Control-Setup`), Mobile & Web simultaneous sync, Cloud MQTT-over-TLS, and offline operation with internet disconnected.
6. **Stage 6 — Long-Duration Soak:** Monitor free heap, uptime, temperature, and Wi-Fi/MQTT reconnection stability.

