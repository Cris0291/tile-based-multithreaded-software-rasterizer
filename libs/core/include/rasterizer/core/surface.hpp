#include <cstddef>
#include <cstdlib>
#include <memory>
#include <tuple>

template <typename T>
concept CacheLIneSize = (64 % sizeof(T) == 0);

template <typename pixel> struct AlignedDeelter {
  void operator()(pixel *ptr) { std::free(ptr); }
};

template <CacheLIneSize PixelType> class Surface {
private:
  static constexpr std::size_t CACHE_LINE_SIZE{64};
  std::size_t height;
  std::size_t width;
  std::size_t width_padded;
  std::unique_ptr<PixelType, AlignedDeelter<PixelType>> surface;
  void init(std::size_t total_bytes);

public:
  Surface(std::size_t _height, std::size_t _width);
  Surface(const Surface &other) = delete;
  Surface(Surface &&other) noexcept;
  Surface &operator=(const Surface &other) = delete;
  Surface &operator=(Surface &&other) noexcept;
  std::tuple<std::size_t, std::size_t, std::size_t> dimensions();
  PixelType *data();
  void fill(PixelType val, std::size_t x, std::size_t y);
};
