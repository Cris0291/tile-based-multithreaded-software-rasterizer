#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <memory>
#include <type_traits>

template <typename T>
concept SurfaceElement =
    (64 % sizeof(T) == 0) && std::is_trivially_copyable_v<T>;

template <typename pixel> struct AlignedDeleter {
  void operator()(pixel *ptr) { std::free(ptr); }
};

template <SurfaceElement PixelType> class Surface {
private:
  static constexpr std::size_t CACHE_LINE_SIZE{64};
  static constexpr std::size_t MAX_DIMENSION{65536};
  static constexpr PixelType INIT_VALUE{};
  std::size_t height{};
  std::size_t width{};
  std::size_t width_padded{};
  std::unique_ptr<PixelType, AlignedDeleter<PixelType>> surface;
  void init();

public:
  Surface(std::size_t _height, std::size_t _width);
  Surface(const Surface &other) = delete;
  Surface(Surface &&other) noexcept;
  Surface &operator=(const Surface &other) = delete;
  Surface &operator=(Surface &&other) noexcept;
  const std::size_t get_height() const;
  const std::size_t get_width() const;
  const std::size_t get_pitch() const;
  PixelType *data();
  const PixelType *data() const;
  void set(PixelType val, std::size_t y, std::size_t x);
  const PixelType at(std::size_t y, std::size_t x);
  void fill(PixelType val);
  PixelType *get_row(std::size_t y);
  const PixelType *get_row(std::size_t y) const;
  std::uint8_t to_RBG8(std::size_t y, std::size_t x);
  float to_float(std::size_t y, std::size_t x);
};
