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
  auto [height, width, width_padded]{surface.dimensions()};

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
  auto [old_height, old_width, old_width_padded]{old_surface.dimensions()};

  // Act
  Surface<float> new_surface{std::move(old_surface)};
  auto [moved_height, moved_width,
        moved_width_padded]{old_surface.dimensions()};
  auto [height, width, width_padded]{new_surface.dimensions()};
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
  auto [height, width, width_padded]{surface.dimensions()};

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
  auto [height, width, width_padded]{surface.dimensions()};
  float *ptr{surface.data()};

  // Act
  surface.fill(5.5, 5, 7);

  // Assert
  EXPECT_EQ(ptr[5 * width_padded + 7], 5.5);
}
