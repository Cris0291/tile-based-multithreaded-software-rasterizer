#include <cstddef>
#include <memory>

class Surface {
private:
  static constexpr std::size_t CACHE_LINE_SIZE{64};
  std::size_t height;
  std::size_t width;
  std::unique_ptr<float> data;

public:
  Surface(std::size_t _height, std::size_t _column);
  ~Surface();
  Surface(const Surface &other) = delete;
  Surface(Surface &&other) noexcept;
  Surface &operator=(const Surface &other) = delete;
  Surface &operator=(Surface &&other) noexcept;
};
