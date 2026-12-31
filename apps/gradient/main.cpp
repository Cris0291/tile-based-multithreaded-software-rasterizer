#include "rasterizer/core/color.hpp"
#include "rasterizer/core/ppm.hpp"
#include "rasterizer/core/surface.hpp"
#include <cstddef>
#include <filesystem>
#include <fstream>

int main(int argc, char *argv[]) {
  std::size_t SURFACE_WIDTH{256};
  std::size_t SURFACE_HEIGHT{256};
  std::filesystem::path output_path =
      std::filesystem::path(RASTERIZER_SOURCE_DIR) / "renders" / "gradient.ppm";
  std::ofstream out(output_path, std::ios::binary);

  Surface<color::RGB8> surface{SURFACE_WIDTH, SURFACE_HEIGHT};

  for (std::size_t y{}; y < SURFACE_HEIGHT; y++) {
    for (std::size_t x{}; x < SURFACE_WIDTH; x++) {
      color::RGB8 rgb8{static_cast<std::uint8_t>(x),
                       static_cast<std::uint8_t>(y), 0, 255};
      surface.set(rgb8, y, x);
    }
  }

  ppm::from_pixels_to_image(surface, out);
}
