#include "rasterizer/core/ppm.hpp"
#include "rasterizer/core/color.hpp"
#include "rasterizer/core/surface.hpp"
#include <ios>
#include <stdexcept>
#include <string>

namespace ppm {

void from_pixels_to_image(Surface<color::RGB8> &pixels,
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

Surface<color::RGB8> from_image_to_pixels(std::istringstream &in) {
  std::size_t MAX_DIMENSION{65536};
  std::string p6{};
  std::string width_height{};
  std::string max_val_str{};
  int height{};
  int width{};
  int max_val{};

  std::getline(in, p6);
  if (p6 != "P6") {
    throw std::runtime_error("magic number does not match unkown format");
  }

  if (!std::getline(in, width_height)) {
    throw std::runtime_error("height and width could not be read wrong format");
  }

  std::istringstream dimensions_res{width_height};
  if (!(dimensions_res >> width >> height)) {
    throw std::runtime_error(
        "height and width could were not in the right format");
  }

  char leftover;
  if (dimensions_res >> leftover) {
    throw std::runtime_error("incorrect format");
  }

  if (height <= 0 || width <= 0 || height > MAX_DIMENSION ||
      width > MAX_DIMENSION) {
    throw std::runtime_error("dimensions are not valid");
  }

  if (std::getline(in, max_val_str)) {
    try {
      max_val = std::stoi(max_val_str);
      if (max_val != 255)
        throw std::runtime_error("max value was not correctly set");
    } catch (...) {
      throw;
    }
  } else {
    throw std::runtime_error("max value could not be read");
  }

  int total_row_size{width * 3};
  std::vector<std::byte> buffer(total_row_size);
  Surface<color::RGB8> pixels{static_cast<std::size_t>(height),
                              static_cast<std::size_t>(width)};
  int n{};
  int size_read{};
  int last_pos_processed{};

  while (n < height) {
    in.read(reinterpret_cast<char *>(buffer.data()), total_row_size);
    std::streamsize bytes_read{in.gcount()};

    if (bytes_read != total_row_size)
      throw std::runtime_error(
          "file is truncated and could not read the whole data");

    process_bytes(buffer, pixels, height);
    n++;
  }

  return pixels;
}

void process_bytes(std::vector<std::byte> &bytes, Surface<color::RGB8> &pixels,
                   const int height) {
  int k{};
  color::RGB8 *row{pixels.get_row(height)};
  for (int i{2}; i < bytes.size(); i += 3) {
    color::RGB8 rgb8{.r = static_cast<std::uint8_t>(bytes[i - 2]),
                     .g = static_cast<std::uint8_t>(bytes[i - 1]),
                     .b = static_cast<std::uint8_t>(bytes[i]),
                     .a = 255};

    row[k] = rgb8;
    k++;
  }
}

void parse_header(std::istringstream &in) {
  HeaderState currState{HeaderState::NewState};
  HeaderState nextState{HeaderState::NewState};
  char currChar{};

  while (in.get(currChar)) {
    switch (currState) {
    case HeaderState::NewState: {
      if ()
    }
    case HeaderState::MagicNumber: {
    }
    case HeaderState::Width: {
    }
    case HeaderState::Height: {
    }
    case HeaderState::MaxValue: {
    }
    case HeaderState::Comment: {
    }
    case HeaderState::WhiteSpace: {
    }
    }
    currState = nextState;
  }
}

} // namespace ppm
