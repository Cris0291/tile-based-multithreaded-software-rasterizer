#pragma once

#include "rasterizer/core/color.hpp"
#include "rasterizer/core/surface.hpp"
#include <array>
#include <cstddef>
#include <cstdint>
#include <sstream>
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

void from_pixels_to_image(Surface<color::RGB8> &pixels,
                          std::ostringstream &out);
Surface<color::RGB8> from_image_to_pixels(std::istringstream &in);
void process_bytes(std::vector<std::byte> &bytes, Surface<color::RGB8> &pixels,
                   const int height);
std::pair<int, int> parse_header(std::istringstream &in);
} // namespace ppm
