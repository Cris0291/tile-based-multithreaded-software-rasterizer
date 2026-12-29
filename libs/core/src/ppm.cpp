#include "rasterizer/core/ppm.hpp"
#include "rasterizer/core/color.hpp"
#include "rasterizer/core/surface.hpp"
#include <ios>
#include <iostream>
#include <string>

namespace ppm {

void from_pixels_to_image(const Surface<color::RGB8> &pixels,
                          std::ostream &out) {
  std::size_t height{pixels.get_height()};
  std::size_t width{pixels.get_width()};
  std::vector<std::uint8_t> buffer;

  // write header
  out << "P6" << "\n";
  out << width << " " << height << "\n";
  out << 255 << "\n";

  // write bytes
  for (int i{}; i < height; i++) {
    std::cerr << " i : " << i << "height : " << height << "\n";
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
    std::cerr << "bytes read : " << bytes_read
              << "total_row_size : " << total_row_size << "\n";

    if (bytes_read != total_row_size)
      throw ParseError("file is truncated and could not read the whole data",
                       ParseErrorDescription::TruncatedPixelRow);

    process_bytes(buffer, pixels, n);
    n++;
    std::cerr << "n : " << n << "height : " << height << "\n";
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
  constexpr static int MAX_DIMENSION{65536};
  HeaderState currState{HeaderState::NewState};
  HeaderState nextState{HeaderState::NewState};
  char currChar{};
  int width{};
  int height{};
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
        throw ParseError("last value of header must be a whitespace",
                         ParseErrorDescription::IncorrectLastSpace);
      }
      continue_loop = false;
      break;
    }
    switch (currState) {
    case HeaderState::NewState: {
      if (!in.get(currChar))
        throw ParseError("header had not the right format",
                         ParseErrorDescription::Truncated);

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
        throw ParseError("header formar is not correct",
                         ParseErrorDescription::WrongPlacedCharacter);
      }

      if (currChar != 'P') {
        throw ParseError("header has not the right format, a copmment "
                         "was not prepended with #",
                         ParseErrorDescription::BadMagicNumber);
      }
      int next{in.peek()};
      if (next == std::char_traits<char>::eof()) {
        throw ParseError("file is truncated or file format is not correct",
                         ParseErrorDescription::Truncated);
      }
      if (static_cast<char>(next) != '6') {
        throw ParseError("magic number was ill-formed",
                         ParseErrorDescription::BadMagicNumber);
      }
      in.get(currChar);
      nextState = HeaderState::NewState;
      after_magic_number = true;

      break;
    }
    case HeaderState::Numeric: {
      if (after_magic_number) {
        if (!width_done) {
          width = width * 10 + (currChar - '0');
        } else {
          height = height * 10 + (currChar - '0');
        }

        int next{in.peek()};
        char next_char{static_cast<char>(next)};
        if (next == std::char_traits<char>::eof()) {
          throw ParseError("file is truncated or file format is not correct",
                           ParseErrorDescription::Truncated);
        }

        while (NumericDigits.at(static_cast<std::uint8_t>(next_char))) {
          in.get(currChar);
          if (!width_done) {
            width = width * 10 + (currChar - '0');
          } else {
            height = height * 10 + (currChar - '0');
          }
          next = in.peek();
          next_char = static_cast<char>(next);
          if (next == std::char_traits<char>::eof()) {
            throw ParseError("file is truncated or file format is not correct",
                             ParseErrorDescription::Truncated);
          }
        }

        if (!width_done) {
          if (width > MAX_DIMENSION || width == 0)
            throw ParseError("width is larger than max value or it is zero",
                             ParseErrorDescription::NotAllowedDimension);

          width_done = true;
        } else {
          if (height > MAX_DIMENSION || height == 0)
            throw ParseError("height larger than max value or it is zero",
                             ParseErrorDescription::NotAllowedDimension);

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
          throw ParseError("max value was ill-formed",
                           ParseErrorDescription::IncorrectLastValue);
        }

        if (!in.get(currChar))
          throw ParseError("header had not the right format",
                           ParseErrorDescription::Truncated);

        if (currChar != '5') {
          throw ParseError("max value was ill-formed",
                           ParseErrorDescription::IncorrectLastValue);
        }

        if (!in.get(currChar))
          throw ParseError("header had not the right format",
                           ParseErrorDescription::Truncated);

        if (currChar != '5') {
          throw ParseError("max value was ill-formed",
                           ParseErrorDescription::IncorrectLastValue);
        }

        header_last_value = true;
      } else {
        throw ParseError("header was ill-formed numbers should only be "
                         "included in width, height or max value",
                         ParseErrorDescription::WrongPlacedNumber);
      }

      nextState = HeaderState::NewState;
      break;
    }
    case HeaderState::Comment: {
      int next{in.peek()};
      char next_char{static_cast<char>(next)};
      if (next == std::char_traits<char>::eof()) {
        throw ParseError("file is truncated or file format is not correct",
                         ParseErrorDescription::Truncated);
      }

      while (!CommentEnding.at(static_cast<std::uint8_t>(next_char))) {
        in.get(currChar);
        next = in.peek();
        if (next == std::char_traits<char>::eof()) {
          throw ParseError("file is truncated or file format is not correct",
                           ParseErrorDescription::Truncated);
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
        throw ParseError("file is truncated or file format is not correct",
                         ParseErrorDescription::Truncated);
      }

      while (WhiteSpaceDigits.at(static_cast<std::uint8_t>(next_char))) {
        in.get(currChar);
        next = in.peek();
        next_char = static_cast<char>(next);
        if (next == std::char_traits<char>::eof()) {
          throw ParseError("file is truncated or file format is not correct",
                           ParseErrorDescription::Truncated);
        }
      }
      nextState = HeaderState::NewState;
      break;
    }
    case HeaderState::Null: {
      throw ParseError("character was not recognize header ill-formed",
                       ParseErrorDescription::UnknownCharacter);
    }
    }
    currState = nextState;
  }

  return {width, height};
}

} // namespace ppm
