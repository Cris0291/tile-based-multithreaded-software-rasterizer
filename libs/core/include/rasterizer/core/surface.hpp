#include <cstddef>
#include <memory>
#include <tuple>

template <typename pixel> struct AlignedDeelter {
  void operator()(pixel *ptr) { free(ptr); }
};

template <typename PixelType> class Surface {
private:
  static constexpr std::size_t CACHE_LINE_SIZE{64};
  std::size_t height;
  std::size_t width;
  std::size_t width_padded;
  std::unique_ptr<float, AlignedDeelter<PixelType>> surface;

public:
  Surface(std::size_t _height, std::size_t _width);
  Surface(const Surface &other) = delete;
  Surface(Surface &&other) noexcept;
  Surface &operator=(const Surface &other) = delete;
  Surface &operator=(Surface &&other) noexcept;
  std::tuple<std::size_t, std::size_t, std::size_t> dimensions();
  PixelType *data();
};
