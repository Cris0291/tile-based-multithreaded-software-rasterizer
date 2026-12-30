#include "rasterizer/core/color.hpp"
#include "rasterizer/core/surface.hpp"
#include <cstddef>

int int main(int argc, char *argv[]) {
  std::size_t SURFACE_WIDTH{256};
  std::size_t SURFACE_HEIGHT{256};

  Surface<color::RGB8> surface{SURFACE_WIDTH, SURFACE_HEIGHT};

  for (std::size_t i{}; i < SURFACE_HEIGHT; i++) {
    for (std::size_t j{}; j < SURFACE_WIDTH; j++) {
    }
  }
}
