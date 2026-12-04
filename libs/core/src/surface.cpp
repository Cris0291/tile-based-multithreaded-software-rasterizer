#include "rasterizer/core/surface.hpp"
#include <cstddef>
#include <cstdlib>
#include <new>
#include <stdexcept>

template <typename PixelType>
Surface<PixelType>::Surface(std::size_t _height, std::size_t _width)
    : height(_height), width(_height) {
  if (height == 0 && width == 0)
    throw std::runtime_error("either height or width are zero");

  std::size_t _width_padded{width};
  std::size_t pixeltype_bytes{sizeof(PixelType)};
  std::size_t cache_line_items{CACHE_LINE_SIZE / pixeltype_bytes};

  if (width % cache_line_items != 0) {
    _width_padded = width + (cache_line_items - (width % cache_line_items));
  }

  std::size_t total_elements{height * _width_padded};
  void *_surface{std::aligned_alloc(CACHE_LINE_SIZE, total_elements)};

  if (_surface == nullptr)
    throw std::bad_alloc();

  surface.reset(static_cast<PixelType *>(_surface));
  width_padded = _width_padded;
}
