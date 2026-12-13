#pragma once

#include "rasterizer/core/color.hpp"
#include "rasterizer/core/surface.hpp"
#include <sstream>

namespace ppm {

void from_pixels_to_image(Surface<color::RGB8> &pixels,
                          std::ostringstream &out);
Surface<color::RGB8> from_image_to_pixels(std::istringstream &in);
} // namespace ppm
