#include "rasterizer/core/ppm.hpp"
#include "rasterizer/core/color.hpp"
#include "rasterizer/core/surface.hpp"
#include <ios>
#include <iostream>
#include <stdexcept>
#include <string>

namespace ppm {

void from_pixels_to_image(const Surface<color::RGB8> &pixels,
                          std::ostream &out) {
  std::size_t height{pixels.get_height()};
  std::size_t width{pixels.get_width()};
  std::vector<std::uint8_t> buffer(width * 3);

  // write header
  out << "P6" << "\n";
  out << width << " " << height << "\n";
  out << 255 << "\n";

  // write bytes
  for (int i{}; i < height; i++) {
    const color::RGB8 *row_rgb8{pixels.get_row(i)};
    for (int j{}; j < width; j++) {
      buffer.push_back(row_rgb8[j].r);
      buffer.push_back(row_rgb8[j].g);
      buffer.push_back(row_rgb8[j].b);
    }
    out.write(reinterpret_cast<const char *>(buffer.data()), buffer.size());
    buffer.clear();
  }
}

Surface<color::RGB8> from_image_to_pixels(std::istream &in) {
  std::size_t MAX_DIMENSION{65536};
  auto [width, height]{parse_header(in)};

  if (height <= 0 || width <= 0 || height > MAX_DIMENSION ||
      width > MAX_DIMENSION) {
    throw std::runtime_error("dimensions are not valid");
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

    process_bytes(buffer, pixels, n);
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

std::pair<int, int> parse_header(std::istream &in) {
  HeaderState currState{HeaderState::NewState};
  HeaderState nextState{HeaderState::NewState};
  char currChar{};
  int width{};
  int height{};
  std::string width_str{};
  std::string height_str{};
  bool width_done{};
  bool height_done{};
  bool after_magic_number{};
  bool after_dimensions{};
  bool header_last_value{};
  bool continue_loop{true};

  while (continue_loop) {
    if (header_last_value) {
      in.get(currChar);

      if (!WhiteSpaceDigits.at(static_cast<char>(currChar))) {
        throw std::runtime_error("last value of header must be a whitespace");
      }
      continue_loop = false;
      break;
    }
    switch (currState) {
    case HeaderState::NewState: {
      if (!in.get(currChar))
        throw std::runtime_error("header had not the right format");

      if (WhiteSpaceDigits.at(static_cast<std::uint8_t>(currChar))) {
        nextState = HeaderState::WhiteSpace;
      } else if (Comment.at(static_cast<std::uint8_t>(currChar))) {
        nextState = HeaderState::Comment;
      } else if (NumericDigits.at(static_cast<std::uint8_t>(currChar))) {
        nextState = HeaderState::Numeric;
      } else if (StringDigits.at(static_cast<std::uint8_t>(currChar))) {
        nextState = HeaderState::Characters;
      } else {
        nextState = HeaderState::Null;
      }
      break;
    }
    case HeaderState::Characters: {
      if (after_magic_number) {
        throw std::runtime_error("header formar is not correct");
      }

      if (currChar != 'P') {
        throw std::runtime_error("header has not the right format, a copmment "
                                 "was not prepended with #");
      }
      int next{in.peek()};
      if (next == std::char_traits<char>::eof()) {
        throw std::runtime_error(
            "file is truncated or file format is not correct");
      }
      if (static_cast<char>(next) != '6') {
        throw std::runtime_error("magic number was ill-formed");
      }
      in.get(currChar);
      nextState = HeaderState::NewState;
      after_magic_number = true;

      break;
    }
    case HeaderState::Numeric: {
      if (after_magic_number) {
        if (!width_done) {
          width_str += currChar;
        } else {
          height_str += currChar;
        }
        int next{in.peek()};
        char next_char{static_cast<char>(next)};
        if (next == std::char_traits<char>::eof()) {
          throw std::runtime_error(
              "file is truncated or file format is not correct");
        }

        while (NumericDigits.at(static_cast<std::uint8_t>(next_char))) {
          in.get(currChar);
          if (!width_done) {
            width_str += currChar;
          } else {
            height_str += currChar;
          }
          next = in.peek();
          next_char = static_cast<char>(next);
          if (next == std::char_traits<char>::eof()) {
            throw std::runtime_error(
                "file is truncated or file format is not correct");
          }
        }

        if (!width_done) {
          width = std::stoi(width_str);
          width_done = true;
        } else {
          height = std::stoi(height_str);
          height_done = true;
        }

        if (width_done && height_done) {
          after_magic_number = false;
          after_dimensions = true;
        }

        nextState = HeaderState::NewState;
        break;
      } else if (after_dimensions) {
        if (currChar != '2') {
          throw std::runtime_error("max value was ill-formed");
        }

        if (!in.get(currChar))
          throw std::runtime_error("header had not the right format");

        if (currChar != '5') {
          throw std::runtime_error("max value was ill-formed");
        }

        if (!in.get(currChar))
          throw std::runtime_error("header had not the right format");

        if (currChar != '5') {
          throw std::runtime_error("max value was ill-formed");
        }

        header_last_value = true;
      } else {
        throw std::runtime_error("header was ill-formed numbers should only be "
                                 "included in width, height or max value");
      }

      nextState = HeaderState::NewState;
      break;
    }
    case HeaderState::Comment: {
      int next{in.peek()};
      char next_char{static_cast<char>(next)};
      if (next == std::char_traits<char>::eof()) {
        throw std::runtime_error(
            "file is truncated or file format is not correct");
      }

      while (!CommentEnding.at(static_cast<std::uint8_t>(next_char))) {
        in.get(currChar);
        next = in.peek();
        if (next == std::char_traits<char>::eof()) {
          throw std::runtime_error(
              "file is truncated or file format is not correct");
        }

        next_char = static_cast<char>(next);
      }

      nextState = HeaderState::NewState;
      break;
    }
    case HeaderState::WhiteSpace: {
      int next{in.peek()};
      char next_char{static_cast<char>(next)};
      if (next == std::char_traits<char>::eof()) {
        throw std::runtime_error(
            "file is truncated or file format is not correct");
      }

      while (WhiteSpaceDigits.at(static_cast<std::uint8_t>(next_char))) {
        in.get(currChar);
        next = in.peek();
        next_char = static_cast<char>(next);
        if (next == std::char_traits<char>::eof()) {
          throw std::runtime_error(
              "file is truncated or file format is not correct");
        }
      }
      nextState = HeaderState::NewState;
      break;
    }
    case HeaderState::Null: {
      throw std::runtime_error("character was not recognize header ill-formed");
    }
    }
    currState = nextState;
  }

  return {width, height};
}

} // namespace ppm
