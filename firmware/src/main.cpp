#include <Arduino.h>
#include "app/firmware_app.h"
#include "firmware_config.h"

namespace {
app::FirmwareApp g_app;
}

void setup() {
  Serial.begin(fw_config::SERIAL_BAUD_RATE);
  g_app.begin();
}

void loop() {
  g_app.tick(millis());
}
