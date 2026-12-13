#include "rasterizer/core/color.hpp"
#include "gtest/gtest.h"

TEST(ColorTests, RoundTripFloat8Bit) {
  // Arrange
  float test_float{1.0};
  std::uint8_t test_8bit{255};

  // Act
  std::uint8_t val_8bit{color::to_8bit(test_float)};
  float val_float{color::to_float(test_8bit)};

  // Assert
  EXPECT_EQ(val_float, 1.0f);
  EXPECT_EQ(val_8bit, 255);
}

TEST(ColorTests, NanClampTest) {
  // Arrange
  float nan{std::numeric_limits<float>::quiet_NaN()};

  // Act
  std::uint8_t res{color::to_8bit(nan)};

  // Assert
  EXPECT_EQ(res, 0);
}

TEST(ColorTests, ClampedFloats) {
  // Arrange
  float neg{-15.5};
  float pos{15.5};

  // Act
  std::uint8_t res_neg{color::to_8bit(neg)};
  std::uint8_t res_pos{color::to_8bit(pos)};

  // Assert
  EXPECT_EQ(res_neg, 0);
  EXPECT_EQ(res_pos, 255);
}

TEST(ColorTests, FromFloatToRound8Bit) {
  // Arrange
  float test_val_1{0.50196};
  float test_val_2{0.498039};
  float test_val_3{0.25098};
  float test_val_4{0.996078};

  // Act
  std::uint8_t res_1{color::to_8bit(test_val_1)};
  std::uint8_t res_2{color::to_8bit(test_val_2)};
  std::uint8_t res_3{color::to_8bit(test_val_3)};
  std::uint8_t res_4{color::to_8bit(test_val_4)};

  // Assert
  EXPECT_EQ(res_1, 128);
  EXPECT_EQ(res_2, 127);
  EXPECT_EQ(res_3, 64);
  EXPECT_EQ(res_4, 254);
}

TEST(ColorTests, From8BitToFloat) {
  // Arrange
  std::uint8_t test_val_1{128};
  std::uint8_t test_val_2{127};
  std::uint8_t test_val_3{64};
  std::uint8_t test_val_4{254};

  // Act
  float res_1{color::to_float(test_val_1)};
  float res_2{color::to_float(test_val_2)};
  float res_3{color::to_float(test_val_3)};
  float res_4{color::to_float(test_val_4)};

  // Assert
  EXPECT_NEAR(res_1, 128.0f / 255.0f, 0.000001f);
  EXPECT_NEAR(res_2, 127.0f / 255.0f, 0.000001f);
  EXPECT_NEAR(res_3, 64.0f / 255.0f, 0.000001f);
  EXPECT_NEAR(res_4, 254.0f / 255.0f, 0.000001f);
}

TEST(ColorTests, FromColorfToRGB8) {
  // Arrange
  color::Colorf colorf{0.0, 0.25, 0.5, 1.0};

  // Act
  color::RGB8 rgb8{color::to_rgb8(colorf)};

  // Assert
  EXPECT_EQ(rgb8.r, 0);
  EXPECT_EQ(rgb8.g, 64);
  EXPECT_EQ(rgb8.b, 128);
  EXPECT_EQ(rgb8.a, 255);
}

TEST(ColorTests, FromRGB8ToColorf) {
  // Arrange
  color::RGB8 rgb8{0, 64, 128, 255};

  // Act
  color::Colorf colorf{color::to_colorf(rgb8)};

  // Assert
  EXPECT_NEAR(colorf.r, 0.0f, 1e-6f);
  EXPECT_NEAR(colorf.g, 64.0f / 255.0f, 1e-6f);
  EXPECT_NEAR(colorf.b, 128.0f / 255.0f, 1e-6f);
  EXPECT_NEAR(colorf.a, 255.0f / 255.0f, 1e-6f);
}
