add_library(rasterizer_core src/surface.cpp)
target_include_directories(rasterizer_core
   PUBLIC
      ${CMAKE_CURRENT_SOURCE_DIR}/include)
