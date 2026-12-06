#include "rasterizer/core/surface.hpp"
#include <cstddef>
#include <cstdlib>
#include <cstring>
#include <new>
#include <stdexcept>

template <CacheLIneSize PixelType>
Surface<PixelType>::Surface(std::size_t _height, std::size_t _width)
    : height(_height), width(_width) {
  if (height == 0 || width == 0) {
    height = 0;
    width = 0;
    width_padded = 0;
    surface = nullptr;

    return;
  }

  std::size_t _width_padded{width};
  std::size_t pixeltype_bytes{sizeof(PixelType)};
  std::size_t cache_line_items{CACHE_LINE_SIZE / pixeltype_bytes};

  if (width % cache_line_items != 0) {
    _width_padded = width + (cache_line_items - (width % cache_line_items));
  }

  std::size_t total_bytes{height * _width_padded * pixeltype_bytes};
  void *_surface{std::aligned_alloc(CACHE_LINE_SIZE, total_bytes)};

  if (_surface == nullptr)
    throw std::bad_alloc();

  surface.reset(static_cast<PixelType *>(_surface));
  width_padded = _width_padded;

  init(total_bytes);
}

template <CacheLIneSize PixelType>
Surface<PixelType>::Surface(Surface &&other) noexcept
    : height(other.height), width(other.width),
      width_padded(other.width_padded) {
  other.height = 0;
  other.width = 0;
  other.width_padded = 0;

  surface = std::move(other.surface);
}

template <CacheLIneSize PixelType>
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

template <CacheLIneSize PixelType>
std::tuple<std::size_t, std::size_t, std::size_t>
Surface<PixelType>::dimensions() {
  return {height, width, width_padded};
}

template <CacheLIneSize PixelType> PixelType *Surface<PixelType>::data() {
  return surface.get();
}

template <CacheLIneSize PixelType>
void Surface<PixelType>::init(std::size_t total_bytes) {
  PixelType *ptr{data()};

  memset(ptr, 0, total_bytes);
}

template <CacheLIneSize PixelType>
void Surface<PixelType>::fill(PixelType value, std::size_t x, std::size_t y) {
  if (x >= height && y >= width) {
    throw std::out_of_range("values for fill are out of range");
  }

  PixelType *ptr{data()};
  ptr[x * width_padded + y] = value;
}

template class Surface<float>;
