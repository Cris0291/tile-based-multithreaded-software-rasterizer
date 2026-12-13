#include "rasterizer/core/color.hpp"
#include <algorithm>
#include <cmath>

namespace color {
float to_float(std::uint8_t val_8) {
  float val_f{val_8 / 255.0f};
  return val_f;
}

std::uint8_t to_8bit(float val_f) {
  if (std::isnan(val_f))
    val_f = 0.0f;

  float ceiled_float{std::round(val_f * 255.0f)};
  float clamped_float{std::clamp(ceiled_float, 0.0f, 255.0f)};
  std::uint8_t val_8{static_cast<std::uint8_t>(clamped_float)};

  return val_8;
}

Colorf to_colorf(RGB8 rgb8) {
  return Colorf{.r = to_float(rgb8.r),
                .g = to_float(rgb8.g),
                .b = to_float(rgb8.b),
                .a = to_float(rgb8.a)};
}

RGB8 to_rgb8(Colorf colorf) {
  return RGB8{.r = to_8bit(colorf.r),
              .g = to_8bit(colorf.g),
              .b = to_8bit(colorf.b),
              .a = to_8bit(colorf.a)};
}
} // namespace color
