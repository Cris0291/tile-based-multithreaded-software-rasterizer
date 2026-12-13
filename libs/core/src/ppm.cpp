#include "rasterizer/core/ppm.hpp"
#include "rasterizer/core/color.hpp"
#include <cstddef>
#include <ios>
#include <stdexcept>
#include <string>
#include <vector>

void ppm::from_pixels_to_image(Surface<color::RGB8> &pixels,
                               std::ostringstream &out) {
  std::size_t height{pixels.get_height()};
  std::size_t width{pixels.get_width()};

  // write header
  out << "P6" << "\n";
  out << width << " " << height << "\n";
  out << 255 << "\n";

  // write bytes
  for (int i{}; i < height; i++) {
    const color::RGB8 *row_rgb8{pixels.get_row(i)};
    for (int j{}; j < width; j++) {
      out << row_rgb8[j].r << row_rgb8[j].g << row_rgb8[j].b;
    }
  }
}

Surface<color::RGB8> ppm::from_image_to_pixels(std::istringstream &in) {
  std::string p6{};
  std::string height_width{};
  std::string max_val_str{};
  int height{};
  int width{};
  int max_val{};

  std::getline(in, p6);
  if (p6 != "P6") {
    throw std::runtime_error("magic number does not match unkown format");
  }

  if (!std::getline(in, height_width)) {
    throw std::runtime_error("height and width could not be read wrong format");
  }

  std::istringstream dimensions_res{height_width};
  if (!(dimensions_res >> height >> width)) {
    throw std::runtime_error(
        "height and width could were not in the right format");
  }

  char leftover;
  if (dimensions_res >> leftover) {
    throw std::runtime_error("incorrect format");
  }

  if (std::getline(in, max_val_str)) {
    try {
      max_val = std::stoi(max_val_str);
    } catch (...) {
      throw;
    }
  } else {
    throw std::runtime_error("max value could not be read");
  }

  std::vector<std::byte> buffer(width * 3);
  int n{};
  int total_row_size{width * 3};

  while (n < height) {
    int internal_row_read{};

    while (internal_row_read < total_row_size) {
      in.read(reinterpret_cast<char *>(buffer.data() + internal_row_read),
              total_row_size - internal_row_read);
      std::streamsize bytes_read{in.gcount()};
      internal_row_read = bytes_read;
    }

    // process row
  }
}
