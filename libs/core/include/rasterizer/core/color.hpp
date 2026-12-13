#pragma once

#include <cstdint>

namespace color {

struct RGB8 {
  std::uint8_t r;
  std::uint8_t g;
  std::uint8_t b;
  std::uint8_t a;
};

struct Colorf {
  float r;
  float g;
  float b;
  float a;
};

float to_float(std::uint8_t val_8);
std::uint8_t to_8bit(float val_f);
Colorf to_colorf(RGB8 rgb8);
RGB8 to_rgb8(Colorf colorf);
} // namespace color
