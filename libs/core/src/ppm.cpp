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
  bool header_last_value{};
  bool continue_loop{true};

  while (continue_loop || in.peek() != std::char_traits<char>::eof()) {
    in.get(currChar);
    switch (currState) {
      if (header_last_value) {
        int next{in.peek()};
        char next_char{static_cast<char>(next)};

        if (!WhiteSpaceDigits.at(static_cast<char>(currChar)) ||
            WhiteSpaceDigits.at(static_cast<char>(next_char)) ||
            next_char == '#') {
          throw std::runtime_error("last value of header must be a whitespace");
        }
        continue_loop = false;
        break;
      }
    case HeaderState::NewState: {
      if (WhiteSpaceDigits.at(static_cast<std::uint8_t>(currChar))) {
        nextState = HeaderState::WhiteSpace;
      } else if (Comment.at(static_cast<std::uint8_t>(currChar))) {
        nextState = HeaderState::Comment;
      } else if (NumericDigits.at(static_cast<std::uint8_t>(currChar))) {
        nextState = HeaderState::Numeric;
      } else if (StringDigits.at(static_cast<std::uint8_t>(currChar))) {
        nextState = HeaderState::Characters;
      }
    }
    case HeaderState::Characters: {
      if (currChar != 'P') {
        throw std::runtime_error("header has not the right format, a copmment "
                                 "was not prepended with #");
      }
      int next{in.peek()};
      if (static_cast<char>(next) != '6') {
        throw std::runtime_error("magic number was ill formed");
      }
      in.get(currChar);
      nextState = HeaderState::NewState;
    }
    case HeaderState::Numeric: {
    }
    case HeaderState::Comment: {
      int next{in.peek()};
      char next_char{static_cast<char>(next)};
      if (next == std::char_traits<char>::eof()) {
        throw std::runtime_error("file is truncated");
      }

      while (!CommentEnding.at(static_cast<std::uint8_t>(next_char))) {
        in.get(currChar);
        next = in.peek();
        if (next == std::char_traits<char>::eof()) {
          throw std::runtime_error("file is truncated");
        }

        next_char = static_cast<char>(next);
      }
    }
    case HeaderState::WhiteSpace: {
      int next{in.peek()};
      char next_char{static_cast<char>(next)};

      while (WhiteSpaceDigits.at(static_cast<std::uint8_t>(next_char))) {
        in.get(currChar);
        next = in.peek();
        next_char = static_cast<char>(next);
      }
    }
    }
    currState = nextState;
  }
}

} // namespace ppm
