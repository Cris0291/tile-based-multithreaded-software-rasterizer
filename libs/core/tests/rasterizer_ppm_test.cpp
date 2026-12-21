#include "rasterizer/core/color.hpp"
#include "rasterizer/core/ppm.hpp"
#include "rasterizer/core/surface.hpp"
#include "gtest/gtest.h"
#include <cstddef>
#include <sstream>

bool compare_surfaces(Surface<color::RGB8> &pixels1,
                      Surface<color::RGB8> &pixels2) {
  const std::size_t height1{pixels1.get_height()};
  const std::size_t width1{pixels1.get_width()};
  const std::size_t height2{pixels2.get_height()};
  const std::size_t width2{pixels2.get_width()};
  const std::size_t width_padded1{pixels1.get_pitch()};
  const std::size_t width_padded2{pixels2.get_pitch()};

  if (width1 != width2 || height1 != height2 ||
      width_padded1 != width_padded2) {
    return false;
  }

  color::RGB8 *data1{pixels1.data()};
  color::RGB8 *data2{pixels2.data()};

  for (int i{}; i < height1; i++) {
    for (int j; j < width1; j++) {
      color::RGB8 &pixel1{data1[i * width_padded1 + j]};
      color::RGB8 &pixel2{data2[i * width_padded2 + j]};
      if (pixel1.r != pixel2.r || pixel1.g != pixel2.g ||
          pixel1.b != pixel2.b) {
        return false;
      }
    }
  }

  return true;
}

TEST(PpmTests, RoundTrip) {
  // Arrange
  Surface<color::RGB8> surface{13, 17};
  color::RGB8 gold_rgb{212, 175, 55, 200};
  color::RGB8 test_rgb{32, 10, 35, 200};
  std::stringstream stream{};
  surface.fill(gold_rgb);
  surface.set(test_rgb, 0, 0);

  // Act
  ppm::from_pixels_to_image(surface, stream);

  // Assert
  Surface<color::RGB8> surface_res{ppm::from_image_to_pixels(stream)};
  bool res{compare_surfaces(surface, surface_res)};
  EXPECT_TRUE(res);
}

TEST(PpmTests, BrokenMagicNumber) {
  // Arrange
  std::string test_header{"P5"};
  std::stringstream test_stream(test_header);

  // Act
  try {
    ppm::from_image_to_pixels(test_stream);
  } catch (const ppm::ParseError &e) {
    // Arrange
    EXPECT_EQ(e.description(), ppm::ParseErrorDescription::BadMagicNumber);
  }
}
