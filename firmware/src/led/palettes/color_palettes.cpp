#include "color_palettes.h"

namespace led_engine {

RgbColor lerpColor(RgbColor a, RgbColor b, uint8_t t) {
  const uint16_t inv = static_cast<uint16_t>(255 - t);
  const uint16_t fwd = static_cast<uint16_t>(t);
  return {
      static_cast<uint8_t>((a.r * inv + b.r * fwd) / 255),
      static_cast<uint8_t>((a.g * inv + b.g * fwd) / 255),
      static_cast<uint8_t>((a.b * inv + b.b * fwd) / 255)};
}

RgbColor scaleColor(RgbColor c, uint8_t scale) {
  return {
      static_cast<uint8_t>((static_cast<uint16_t>(c.r) * scale) / 255),
      static_cast<uint8_t>((static_cast<uint16_t>(c.g) * scale) / 255),
      static_cast<uint8_t>((static_cast<uint16_t>(c.b) * scale) / 255)};
}

RgbColor hsvToRgb(uint8_t h, uint8_t s, uint8_t v) {
  if (s == 0) {
    return {v, v, v};
  }
  const uint8_t region = h / 43;
  const uint8_t remainder = static_cast<uint8_t>((h - (region * 43)) * 6);
  const uint8_t p = static_cast<uint8_t>((static_cast<uint16_t>(v) * (255 - s)) >> 8);
  const uint8_t q = static_cast<uint8_t>(
      (static_cast<uint16_t>(v) * (255 - ((static_cast<uint16_t>(s) * remainder) >> 8))) >> 8);
  const uint8_t t = static_cast<uint8_t>(
      (static_cast<uint16_t>(v) * (255 - ((static_cast<uint16_t>(s) * (255 - remainder)) >> 8))) >> 8);

  switch (region) {
    case 0:
      return {v, t, p};
    case 1:
      return {q, v, p};
    case 2:
      return {p, v, t};
    case 3:
      return {p, q, v};
    case 4:
      return {t, p, v};
    default:
      return {v, p, q};
  }
}

RgbColor samplePalette(const Palette4& palette, uint8_t pos) {
  if (pos < 85) {
    return lerpColor(palette.stops[0], palette.stops[1], static_cast<uint8_t>((pos * 255) / 85));
  }
  if (pos < 170) {
    return lerpColor(palette.stops[1], palette.stops[2], static_cast<uint8_t>(((pos - 85) * 255) / 85));
  }
  return lerpColor(palette.stops[2], palette.stops[3], static_cast<uint8_t>(((pos - 170) * 255) / 85));
}

}  // namespace led_engine
