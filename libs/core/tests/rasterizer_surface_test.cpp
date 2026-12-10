#include "rasterizer/core/surface.hpp"
#include "gtest/gtest.h"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <utility>

TEST(SurfaceTests, AddressAlignment) {
  // Arrange
  std::size_t CACHE_LINE_SIZE{64};
  Surface<float> surface{10, 13};
  // Act
  float *addr{surface.data()};
  std::uintptr_t addr_ptr{reinterpret_cast<std::uintptr_t>(addr)};
  // Assert
  EXPECT_EQ((addr_ptr & (CACHE_LINE_SIZE - 1)), 0);
}

TEST(SurfaceTests, RowAlignment) {
  // Arrange
  std::size_t CACHE_LINE_SIZE{64};
  Surface<float> surface{10, 13};
  float *ptr{surface.data()};

  // Act
  std::size_t height{surface.get_height()};
  std::size_t width{surface.get_width()};
  std::size_t width_padded{surface.get_pitch()};

  // Assert
  for (int i{}; i < height; i++) {
    std::uintptr_t addr_ptr{
        reinterpret_cast<std::uintptr_t>(&ptr[i * width_padded + 0])};
    EXPECT_EQ((addr_ptr & (CACHE_LINE_SIZE - 1)), 0);
  }
}

TEST(SurfaceTests, MovedSurface) {
  // Arrange
  Surface<float> old_surface{10, 13};
  float *old_ptr{old_surface.data()};
  std::size_t old_height{old_surface.get_height()};
  std::size_t old_width{old_surface.get_width()};
  std::size_t old_width_padded{old_surface.get_pitch()};

  // Act
  Surface<float> new_surface{std::move(old_surface)};
  std::size_t moved_height{old_surface.get_height()};
  std::size_t moved_width{old_surface.get_width()};
  std::size_t moved_width_padded{old_surface.get_pitch()};
  float *moved_ptr{old_surface.data()};

  std::size_t height{new_surface.get_height()};
  std::size_t width{new_surface.get_width()};
  std::size_t width_padded{new_surface.get_pitch()};

  float *new_ptr{new_surface.data()};

  // Assert
  EXPECT_EQ(moved_height, 0);
  EXPECT_EQ(moved_width, 0);
  EXPECT_EQ(moved_width_padded, 0);
  EXPECT_EQ(height, old_height);
  EXPECT_EQ(width, old_width);
  EXPECT_EQ(width_padded, old_width_padded);
  EXPECT_EQ(old_ptr, new_ptr);
  EXPECT_EQ(moved_ptr, nullptr);
}

TEST(SurfaceTests, InitToZero) {
  // Arrange
  Surface<float> surface{10, 13};
  std::size_t height{surface.get_height()};
  std::size_t width{surface.get_width()};
  std::size_t width_padded{surface.get_pitch()};

  // Act
  float *ptr{surface.data()};

  // Asset
  for (int i{}; i < height; i++) {
    for (int j{}; j < width_padded; j++) {
      EXPECT_EQ(ptr[i * width_padded + j], 0);
    }
  }
}

TEST(SurfaceTests, FillTest) {
  // Arrange
  Surface<float> surface{10, 13};
  std::size_t height{surface.get_height()};
  std::size_t width{surface.get_width()};
  std::size_t width_padded{surface.get_pitch()};
  float *ptr{surface.data()};

  // Act
  surface.fill(5.5);

  // Assert
  for (int i{}; i < height; i++) {
    for (int j{}; j < width_padded; j++) {
      if (j >= width) {
        EXPECT_EQ(ptr[i * width_padded + j], 0.0);
      } else {
        EXPECT_EQ(ptr[i * width_padded + j], 5.5);
      }
    }
  }
}

TEST(SurfaceTests, AtTest) {
  // Arrange
  Surface<float> surface{10, 13};
  std::size_t height{surface.get_height()};
  std::size_t width{surface.get_width()};
  std::size_t width_padded{surface.get_pitch()};
  float *ptr{surface.data()};

  // Act
  for (int i{}; i < height; i++) {
    for (int j{}; j < width_padded; j++) {
      if (j < width) {
        int temp_i = i + 1;
        int temp_j = i + 2;
        int temp_val = temp_i * temp_j;
        surface.set(temp_val, i, j);
      }
    }
  }

  // Assert
  for (int i{}; i < height; i++) {
    for (int j{}; j < width_padded; j++) {
      if (j >= width) {
        EXPECT_EQ(ptr[i * width_padded + j], 0.0);
      }

      if (j < width) {
        int temp_i = i + 1;
        int temp_j = i + 2;
        int temp_val = temp_i * temp_j;
        float res{surface.at(i, j)};
        EXPECT_EQ(res, temp_val);
      }
    }
  }
}

TEST(SurfaceTests, RowPointerTest) {
  // Arrange
  Surface<float> surface{10, 13};
  std::size_t height{surface.get_height()};
  std::size_t width{surface.get_width()};
  std::size_t width_padded{surface.get_pitch()};
  float *ptr{surface.data()};

  // Assert
  for (int i{}; i < height; i++) {
    float *row_ptr{surface.get_row(i)};
    EXPECT_EQ(&ptr[i * width_padded + 0], row_ptr);
  }
}

TEST(SurfaceTests, DimensionsTest) {
  // Arrange
  Surface<float> surface{10, 13};

  // Act
  std::size_t height{surface.get_height()};
  std::size_t width{surface.get_width()};

  // Assert
  EXPECT_EQ(height, 10);
  EXPECT_EQ(width, 13);
}

TEST(SurfaceTests, CornerPixelTest) {
  // Arrange
  Surface<float> surface{7, 21};
  std::size_t height{surface.get_height()};
  std::size_t width{surface.get_width()};
  std::size_t width_padded{surface.get_pitch()};
  float *ptr{surface.data()};
  surface.fill(7.0);

  // Act
  surface.set(10.5, 0, 0);
  surface.set(3.2, 6, 0);
  surface.set(24.7, 0, 20);
  surface.set(18.5, 6, 20);

  // Assert
  for (int i{}; i < height; i++) {
    for (int j{}; j < width_padded; j++) {
      if (j >= width) {
        EXPECT_EQ(ptr[i * width_padded + j], 0.0);
      }

      if (j < width) {
        float res{surface.at(i, j)};
        if (!(i == 0 && j == 0) && !(i == 6 && j == 0) &&
            !(i == 0 && j == 20) && !(i == 6 && j == 20)) {
          EXPECT_EQ(res, 7.0);
        }
      }
    }
  }

  EXPECT_EQ(surface.at(0, 0), 10.5f);
  EXPECT_EQ(surface.at(6, 0), 3.2f);
  EXPECT_EQ(surface.at(0, 20), 24.7f);
  EXPECT_EQ(surface.at(6, 20), 18.5f);
  EXPECT_EQ(surface.at(0, 0), *surface.get_row(0));
  EXPECT_EQ(surface.at(6, 0), *surface.get_row(6));
}

TEST(SurfaceTests, MovedOperatorSurface) {
  // Arrange
  Surface<float> old_surface{10, 13};
  float *old_ptr{old_surface.data()};
  std::size_t old_height{old_surface.get_height()};
  std::size_t old_width{old_surface.get_width()};
  std::size_t old_width_padded{old_surface.get_pitch()};

  // Act
  Surface<float> new_surface{2, 3};
  new_surface = std::move(old_surface);
  std::size_t moved_height{old_surface.get_height()};
  std::size_t moved_width{old_surface.get_width()};
  std::size_t moved_width_padded{old_surface.get_pitch()};
  float *moved_ptr{old_surface.data()};

  std::size_t height{new_surface.get_height()};
  std::size_t width{new_surface.get_width()};
  std::size_t width_padded{new_surface.get_pitch()};

  float *new_ptr{new_surface.data()};

  // Assert
  EXPECT_EQ(moved_height, 0);
  EXPECT_EQ(moved_width, 0);
  EXPECT_EQ(moved_width_padded, 0);
  EXPECT_EQ(height, old_height);
  EXPECT_EQ(width, old_width);
  EXPECT_EQ(width_padded, old_width_padded);
  EXPECT_EQ(old_ptr, new_ptr);
  EXPECT_EQ(moved_ptr, nullptr);
}

TEST(SurfaceTests, EmptySurface) {
  // Arrange
  Surface<float> surface_empty_1{0, 0};
  Surface<float> surface_empty_2{13, 0};
  Surface<float> surface_empty_3{0, 13};

  // Act
  std::size_t height_1{surface_empty_1.get_height()};
  std::size_t width_1{surface_empty_1.get_width()};
  std::size_t width_padded_1{surface_empty_1.get_pitch()};

  std::size_t height_2{surface_empty_2.get_height()};
  std::size_t width_2{surface_empty_2.get_width()};
  std::size_t width_padded_2{surface_empty_2.get_pitch()};

  std::size_t height_3{surface_empty_3.get_height()};
  std::size_t width_3{surface_empty_3.get_width()};
  std::size_t width_padded_3{surface_empty_3.get_pitch()};

  // Assert
  EXPECT_EQ(height_1, 0);
  EXPECT_EQ(width_1, 0);
  EXPECT_EQ(width_padded_1, 0);
  EXPECT_EQ(height_2, 0);
  EXPECT_EQ(width_2, 0);
  EXPECT_EQ(width_padded_2, 0);
  EXPECT_EQ(height_3, 0);
  EXPECT_EQ(width_3, 0);
  EXPECT_EQ(width_padded_3, 0);
}

TEST(SurfaceTests, RoundTripFloat8Bit) {
  // Arrange
  Surface<float> surface_float{22, 77};
  Surface<std::uint8_t> surface_8bit{22, 77};
  std::size_t y{10};
  std::size_t x{14};
  float test_float{1.0};
  std::uint8_t test_8bit{255};

  // Act
  surface_float.set(test_float, y, x);
  surface_8bit.set(test_8bit, y, x);
  std::uint8_t val_8bit{surface_float.to_8bit(y, x)};
  float val_float{surface_8bit.to_float(y, x)};

  // Assert
  EXPECT_EQ(val_float, 1.0f);
  EXPECT_EQ(val_8bit, 255);
}

TEST(SurfaceTests, NanClampTest) {
  // Arrange
  Surface<float> surface{22, 77};
  float nan{std::numeric_limits<float>::quiet_NaN()};
  std::size_t y{17};
  std::size_t x{20};

  // Act
  surface.set(nan, y, x);
  std::uint8_t res{surface.to_8bit(y, x)};

  // Assert
  EXPECT_EQ(res, 0);
}

TEST(SurfaceTests, ClampedFloats) {
  // Arrange
  Surface<float> surface{22, 77};
  float neg{-15.5};
  float pos{15.5};
  std::size_t y_negative{17};
  std::size_t x_negative{20};
  std::size_t y_positive{9};
  std::size_t x_positive{7};

  // Act
  surface.set(neg, y_negative, x_negative);
  surface.set(pos, y_positive, x_positive);
  std::uint8_t res_neg{surface.to_8bit(y_negative, x_negative)};
std:
  uint8_t res_pos{surface.to_8bit(y_positive, x_positive)};

  // Assert
  EXPECT_EQ(res_neg, 0);
  EXPECT_EQ(res_pos, 255);
}

TEST(SurfaceTests, FromFloatToRound8Bit) {
  // Arrange
  Surface<float> surface{32, 87};
  float test_val_1{0.50196};
  float test_val_2{0.498039};
  float test_val_3{0.25098};
  float test_val_4{0.996078};

  std::size_t y_pos_1{5};
  std::size_t x_pos_1{7};
  std::size_t y_pos_2{11};
  std::size_t x_pos_2{25};
  std::size_t y_pos_3{14};
  std::size_t x_pos_3{50};
  std::size_t y_pos_4{30};
  std::size_t x_pos_4{37};

  // Act
  surface.set(test_val_1, y_pos_1, x_pos_1);
  surface.set(test_val_2, y_pos_2, x_pos_2);
  surface.set(test_val_3, y_pos_3, x_pos_3);
  surface.set(test_val_4, y_pos_4, x_pos_4);

  std::uint8_t res_1{surface.to_8bit(y_pos_1, x_pos_1)};
  std::uint8_t res_2{surface.to_8bit(y_pos_2, x_pos_2)};
  std::uint8_t res_3{surface.to_8bit(y_pos_3, x_pos_3)};
  std::uint8_t res_4{surface.to_8bit(y_pos_4, x_pos_4)};

  // Assert
  EXPECT_EQ(res_1, 128);
  EXPECT_EQ(res_2, 127);
  EXPECT_EQ(res_3, 64);
  EXPECT_EQ(res_4, 254);
}

TEST(SurfaceTests, From8BitToFloat) {
  // Arrange
  Surface<std::uint8_t> surface{32, 87};
  std::uint8_t test_val_1{128};
  std::uint8_t test_val_2{127};
  std::uint8_t test_val_3{64};
  std::uint8_t test_val_4{254};

  std::size_t y_pos_1{5};
  std::size_t x_pos_1{7};
  std::size_t y_pos_2{11};
  std::size_t x_pos_2{25};
  std::size_t y_pos_3{14};
  std::size_t x_pos_3{50};
  std::size_t y_pos_4{30};
  std::size_t x_pos_4{37};

  // Act
  surface.set(test_val_1, y_pos_1, x_pos_1);
  surface.set(test_val_2, y_pos_2, x_pos_2);
  surface.set(test_val_3, y_pos_3, x_pos_3);
  surface.set(test_val_4, y_pos_4, x_pos_4);

  float res_1{surface.to_float(y_pos_1, x_pos_1)};
  float res_2{surface.to_float(y_pos_2, x_pos_2)};
  float res_3{surface.to_float(y_pos_3, x_pos_3)};
  float res_4{surface.to_float(y_pos_4, x_pos_4)};

  // Assert
  EXPECT_EQ(res_1, 0.50196);
  EXPECT_EQ(res_2, 0.498039);
  EXPECT_EQ(res_3, 0.25098);
  EXPECT_EQ(res_4, 0.996078);
}
