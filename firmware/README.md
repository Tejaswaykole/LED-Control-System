# ESP32 Firmware (`firmware/`)

> **Status:** **Phase 3 — ESP32 Firmware & Hardware Integration** (Foundation & HAL Implemented; Physical Hardware Verification Pending)

## Target Controller & Hardware
- **Controller:** ESP32 DevKit V1 (`ESP32-WROOM-32`) via PlatformIO + Arduino framework (`platformio.ini`)
- **LED Installation:** 92-pixel square perimeter (reference start: LED 7 near middle of top edge)
- **Sensors:** KY-037 microphone (analog ADC) + Capacitive touch sensor (mode switching)
- **Safety Gate:** `LED_HARDWARE_VERIFIED = false` in `include/hardware_config.h` keeps physical output disarmed until [docs/HARDWARE_VALIDATION.md](../docs/HARDWARE_VALIDATION.md) is completed.

## Structure
- `platformio.ini` — Target `esp32doit-devkit-v1` + `native` test environment
- `include/hardware_config.h` — Centralized candidate pins, verification gates, and 92-pixel layout
- `include/firmware_config.h` — Firmware version, brightness ceiling/default (`155/255`), sampling, and debounce settings
- `src/main.cpp` — Arduino `setup()` / `loop()` entry point
- `src/app/` — Non-blocking `FirmwareApp` orchestrator
- `src/config/` — `PixelMapping` 92-pixel calibration system
- `src/led/` — `SafeLedDriver` abstraction + `BrightnessManager`
- `src/sensors/` — `Ky037Audio` non-blocking ADC baseline & amplitude processor
- `src/input/` — `TouchSensor` debounced edge detector
- `src/diagnostics/` — `SerialDiagnostics` structured telemetry logger
- `test/test_native/` — Unity unit tests runnable without physical hardware
