#include "rasterizer/core/surface.hpp"
#include "gtest/gtest.h"
#include <cstdint>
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

TEST(SurfaceTests, RowAlignemt) {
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
  surface.set(5.5, 5, 7);

  // Act
  for (int i{}; i < height; i++) {
    for (int j{}; j < width_padded; j++) {
      if (j < width) {
        surface.set(5.5, i, j);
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
        float res{surface.at(i, j)};
        EXPECT_EQ(res, 5.5);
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

TEST(SurfaceTests, DiemnsionsTest) {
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
        if ((i != 0 && i != 6) && (j != 0 && j != 20)) {
          EXPECT_EQ(res, 7.0);
        }
      }
    }
  }

  EXPECT_EQ(surface.at(0, 0), 10.5f);
  EXPECT_EQ(surface.at(6, 0), 3.2f);
  EXPECT_EQ(surface.at(0, 20), 24.7f);
  EXPECT_EQ(surface.at(6, 20), 18.5f);
}

TEST(SurfaceTests, MovedOperatorSurface) {
  // Arrange
  Surface<float> old_surface{10, 13};
  float *old_ptr{old_surface.data()};
  std::size_t old_height{old_surface.get_height()};
  std::size_t old_width{old_surface.get_width()};
  std::size_t old_width_padded{old_surface.get_pitch()};

  // Act
  Surface<float> new_surface = std::move(old_surface);
  std::size_t moved_height{old_surface.get_height()};
  std::size_t moved_width{old_surface.get_width()};
  std::size_t moved_width_padded{old_surface.get_pitch()};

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
}
