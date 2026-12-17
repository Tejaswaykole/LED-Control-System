#pragma once

#include <cstdint>
#include "led/led_driver.h"

namespace led_engine {

using RgbColor = led_driver::RgbColor;

struct Palette4 {
  RgbColor stops[4];
};

RgbColor lerpColor(RgbColor a, RgbColor b, uint8_t t);
RgbColor scaleColor(RgbColor c, uint8_t scale);
RgbColor hsvToRgb(uint8_t h, uint8_t s, uint8_t v);
RgbColor samplePalette(const Palette4& palette, uint8_t pos);

}  // namespace led_engine
