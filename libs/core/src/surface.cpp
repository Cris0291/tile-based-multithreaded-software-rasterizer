#include "rasterizer/core/surface.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <new>
#include <type_traits>

template <SurfaceElement PixelType>
Surface<PixelType>::Surface(std::size_t _height, std::size_t _width)
    : height(_height), width(_width) {
  if (height == 0 || width == 0 || height > MAX_DIMENSION ||
      width > MAX_DIMENSION) {
    height = 0;
    width = 0;
    surface = nullptr;

    return;
  }

  std::size_t _width_padded{width};
  std::size_t pixeltype_bytes{sizeof(PixelType)};
  std::size_t cache_line_items{CACHE_LINE_SIZE / pixeltype_bytes};

  if (width % cache_line_items != 0) {
    _width_padded = width + (cache_line_items - (width % cache_line_items));
  }

  std::size_t _total_bytes{height * _width_padded * pixeltype_bytes};
  void *_surface{std::aligned_alloc(CACHE_LINE_SIZE, _total_bytes)};

  if (_surface == nullptr)
    throw std::bad_alloc();

  surface.reset(static_cast<PixelType *>(_surface));
  width_padded = _width_padded;

  init();
}

template <SurfaceElement PixelType>
Surface<PixelType>::Surface(Surface &&other) noexcept
    : height(other.height), width(other.width),
      width_padded(other.width_padded) {
  other.height = 0;
  other.width = 0;
  other.width_padded = 0;

  surface = std::move(other.surface);
}

template <SurfaceElement PixelType>
Surface<PixelType> &Surface<PixelType>::operator=(Surface &&other) noexcept {
  if (this == &other) {
    return *this;
  }

  height = other.height;
  width = other.width;
  width_padded = other.width_padded;
  surface = std::move(other.surface);

  other.height = 0;
  other.width = 0;
  other.width_padded = 0;

  return *this;
}

template <SurfaceElement PixelType>
const std::size_t Surface<PixelType>::get_height() const {
  return height;
}

template <SurfaceElement PixelType>
const std::size_t Surface<PixelType>::get_width() const {
  return width;
}

template <SurfaceElement PixelType>
const std::size_t Surface<PixelType>::get_pitch() const {
  return width_padded;
}

template <SurfaceElement PixelType> PixelType *Surface<PixelType>::data() {
  return surface.get();
}

template <SurfaceElement PixelType>
const PixelType *Surface<PixelType>::data() const {
  return surface.get();
}

template <SurfaceElement PixelType>
void Surface<PixelType>::set(PixelType value, std::size_t y, std::size_t x) {
  assert((y < height && x < width) && "values for set are out of range");

  PixelType *ptr{data()};
  ptr[y * width_padded + x] = value;
}

template <SurfaceElement PixelType>
const PixelType Surface<PixelType>::at(std::size_t y, std::size_t x) {
  assert((y < height && x < width) && "values for set are out of range");

  PixelType *ptr{data()};
  return ptr[y * width_padded + x];
}

template <SurfaceElement PixelType>
void Surface<PixelType>::fill(PixelType val) {
  PixelType *ptr{data()};

  for (int i{}; i < height; i++) {
    for (int j{}; j < width; j++) {
      ptr[i * width_padded + j] = val;
    }
  }
}

template <SurfaceElement PixelType> void Surface<PixelType>::init() {
  PixelType *ptr{data()};

  for (int i{}; i < height; i++) {
    for (int j{}; j < width_padded; j++) {
      ptr[i * width_padded + j] = INIT_VALUE;
    }
  }
}

template <SurfaceElement PixelType>
const PixelType *Surface<PixelType>::get_row(std::size_t y) const {
  assert((y < height) && "values for height are out of range");
  const PixelType *ptr{data()};

  return &ptr[y * width_padded + 0];
}

template <SurfaceElement PixelType>
PixelType *Surface<PixelType>::get_row(std::size_t y) {
  assert((y < height) && "values for height are out of range");
  PixelType *ptr{data()};

  return &ptr[y * width_padded + 0];
}

template <SurfaceElement PixelType>
std::uint8_t Surface<PixelType>::to_8bit(std::size_t y, std::size_t x) {
  assert((y < height && x < width) && "values for set are out of range");

  PixelType *ptr{data()};
  PixelType val_f{ptr[y * width_padded + x]};

  if constexpr (std::is_same_v<PixelType, std::uint8_t>) {
    return val_f;
  }

  if (std::isnan(val_f))
    val_f = 0.0f;

  float ceiled_float{std::ceil(val_f * 255.0f)};
  float clamped_float{std::clamp(ceiled_float, 0.0f, 255.0f)};
  std::uint8_t val_8{static_cast<std::uint8_t>(clamped_float)};

  return val_8;
}

template <SurfaceElement PixelType>
float Surface<PixelType>::to_float(std::size_t y, std::size_t x) {
  assert((y < height && x < width) && "values for set are out of range");

  PixelType *ptr{data()};
  PixelType val_8{ptr[y * width_padded + x]};

  if constexpr (std::is_same_v<PixelType, float>) {
    return val_8;
  }

  float val_f{val_8 / 255.0f};
  return val_f;
}

template class Surface<float>;
template class Surface<std::uint8_t>;
