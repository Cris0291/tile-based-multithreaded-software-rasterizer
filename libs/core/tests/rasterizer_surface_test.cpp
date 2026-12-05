#include "rasterizer/core/surface.hpp"
#include "gtest/gtest.h"
#include <cstdint>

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
