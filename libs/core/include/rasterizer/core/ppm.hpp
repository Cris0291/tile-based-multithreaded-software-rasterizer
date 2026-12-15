#pragma once

#include "rasterizer/core/color.hpp"
#include "rasterizer/core/surface.hpp"
#include <cstddef>
#include <sstream>
#include <vector>

namespace ppm {

void from_pixels_to_image(Surface<color::RGB8> &pixels,
                          std::ostringstream &out);
Surface<color::RGB8> from_image_to_pixels(std::istringstream &in);
void process_bytes(std::vector<std::byte> &bytes, Surface<color::RGB8> &pixels,
                   const int height);
} // namespace ppm
