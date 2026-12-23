#include "rasterizer/core/color.hpp"
#include "rasterizer/core/ppm.hpp"
#include "rasterizer/core/surface.hpp"
#include "gtest/gtest.h"
#include <cstddef>
#include <sstream>
#include <string>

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

TEST(PpmTests, BrokenMagicNumberWrongLetter) {
  // Arrange
  std::string test_header{"A5"};
  std::stringstream test_stream(test_header);

  // Act
  try {
    ppm::from_image_to_pixels(test_stream);
  } catch (const ppm::ParseError &e) {
    // Arrange
    EXPECT_EQ(e.description(), ppm::ParseErrorDescription::BadMagicNumber);
  }
}

TEST(PpmTests, P6AloneTruncatedFile) {
  // Arrange
  std::string test_header{"P6"};
  std::stringstream test_stream(test_header);

  // Act
  try {
    ppm::from_image_to_pixels(test_stream);
  } catch (const ppm::ParseError &e) {
    // Arrange
    EXPECT_EQ(e.description(), ppm::ParseErrorDescription::Truncated);
  }
}
TEST(PpmTests, TruncatedDimension) {
  // Arrange
  std::string test_header{"P6 13"};
  std::stringstream test_stream(test_header);

  // Act
  try {
    ppm::from_image_to_pixels(test_stream);
  } catch (const ppm::ParseError &e) {
    // Arrange
    EXPECT_EQ(e.description(), ppm::ParseErrorDescription::Truncated);
  }
}

TEST(PpmTests, MaxValueTruncated) {
  // Arrange
  std::string test_header1{"P6 13 2"};
  std::stringstream test_stream1(test_header1);
  std::string test_header2{"P6 13 2"};
  std::stringstream test_stream2(test_header2);

  // Act
  try {
    ppm::from_image_to_pixels(test_stream1);
  } catch (const ppm::ParseError &e) {
    // Arrange
    EXPECT_EQ(e.description(), ppm::ParseErrorDescription::Truncated);
  }

  // Act
  try {
    ppm::from_image_to_pixels(test_stream2);
  } catch (const ppm::ParseError &e) {
    // Arrange
    EXPECT_EQ(e.description(), ppm::ParseErrorDescription::Truncated);
  }
}

TEST(PpmTests, DimensionsZero) {
  // Arrange
  std::string test_header{"P6 13 0 0"};
  std::stringstream test_stream(test_header);

  // Act
  try {
    ppm::from_image_to_pixels(test_stream);
  } catch (const ppm::ParseError &e) {
    // Arrange
    EXPECT_EQ(e.description(), ppm::ParseErrorDescription::NotAllowedDimension);
  }
}

TEST(PpmTests, DimensionsOverMaxValue) {
  // Arrange
  std::string test_header{"P6 66000 66000 255"};
  std::stringstream test_stream(test_header);

  // Act
  try {
    ppm::from_image_to_pixels(test_stream);
  } catch (const ppm::ParseError &e) {
    // Arrange
    EXPECT_EQ(e.description(), ppm::ParseErrorDescription::NotAllowedDimension);
  }
}

TEST(PpmTests, WrongMaxValue) {
  // Arrange
  std::string test_header1{"P6 10 10 254"};
  std::stringstream test_stream1(test_header1);
  std::string test_header2{"P6 10 10 2555"};
  std::stringstream test_stream2(test_header2);

  // Act
  try {
    ppm::from_image_to_pixels(test_stream1);
  } catch (const ppm::ParseError &e) {
    // Arrange
    EXPECT_EQ(e.description(), ppm::ParseErrorDescription::IncorrectLastValue);
  }

  // Act
  try {
    ppm::from_image_to_pixels(test_stream2);
  } catch (const ppm::ParseError &e) {
    // Arrange
    EXPECT_EQ(e.description(), ppm::ParseErrorDescription::IncorrectLastSpace);
  }
}

TEST(PpmTests, UnknownCharacter) {
  // Arrange
  std::string test_header{"P6 &*"};
  std::stringstream test_stream(test_header);

  // Act
  try {
    ppm::from_image_to_pixels(test_stream);
  } catch (const ppm::ParseError &e) {
    // Arrange
    EXPECT_EQ(e.description(), ppm::ParseErrorDescription::UnknownCharacter);
  }
}

TEST(PpmTests, PixelDataCutShort) {
  // Arrange
  Surface<color::RGB8> surface{13, 17};
  color::RGB8 gold_rgb{212, 175, 55, 200};
  color::RGB8 test_rgb{32, 10, 35, 200};
  std::stringstream stream{};
  surface.fill(gold_rgb);
  surface.set(test_rgb, 0, 0);

  // Act
  ppm::from_pixels_to_image(surface, stream);
  std::string temp_str{stream.str()};
  temp_str.pop_back();
  std::stringstream cut_short_stream(temp_str);

  // Assert
  try {
    Surface<color::RGB8> surface_res{
        ppm::from_image_to_pixels(cut_short_stream)};
  } catch (const ppm::ParseError &e) {
    EXPECT_EQ(e.description(), ppm::ParseErrorDescription::TruncatedPixelRow);
  }
}
