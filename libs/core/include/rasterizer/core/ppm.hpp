#pragma once

#include "rasterizer/core/color.hpp"
#include "rasterizer/core/surface.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <istream>
#include <ostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

namespace ppm {
enum class HeaderState {
  NewState,
  Characters,
  Numeric,
  Comment,
  WhiteSpace,
  Null
};

static constexpr auto make_table(const std::string_view characters) {
  std::array<bool, 256> lut{0};
  for (const auto s : characters) {
    lut.at(static_cast<std::uint8_t>(s)) = true;
  }

  return lut;
};
constexpr auto WhiteSpaceDigits = make_table(" \t\n\r\v\f");
constexpr auto NumericDigits = make_table("0123456789");
constexpr auto Comment = make_table("#");
constexpr auto CommentEnding = make_table(" \n\r");
constexpr auto StringDigits =
    make_table("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ");

void from_pixels_to_image(const Surface<color::RGB8> &pixels,
                          std::ostream &out);
Surface<color::RGB8> from_image_to_pixels(std::istream &in);
void process_bytes(std::vector<std::byte> &bytes, Surface<color::RGB8> &pixels,
                   const int height);
std::pair<int, int> parse_header(std::istream &in);

enum class ParseErrorDescription {
  Null,
  Truncated,
  TruncatedPixelRow,
  BadMagicNumber,
  NotAllowedDimension,
  IncorrectLastValue,
  IncorrectLastSpace,
  WrongPlacedCharacter,
  WrongPlacedNumber,
  UnknownCharacter
};

class ParseError : std::runtime_error {
private:
  ParseErrorDescription error_description{ParseErrorDescription::Null};

public:
  using std::runtime_error::runtime_error;
  ParseError(const std::string &msg, ParseErrorDescription description)
      : std::runtime_error(msg), error_description(description) {}
  const ParseErrorDescription description() const noexcept {
    return error_description;
  }
};
} // namespace ppm
