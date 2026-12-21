add_library(rasterizer_core src/surface.cpp src/color.cpp src/ppm.cpp)
target_include_directories(rasterizer_core
   PUBLIC
      ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(surface_tests tests/rasterizer_surface_test.cpp)
target_link_libraries(surface_tests PRIVATE rasterizer_core GTest::gtest_main)

add_executable(color_tests tests/rasterizer_color_test.cpp)
target_link_libraries(color_tests PRIVATE rasterizer_core GTest::gtest_main)

add_executable(ppm_tests tests/rasterizer_ppm_test.cpp)
target_link_libraries(ppm_tests PRIVATE rasterizer_core GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(surface_tests)
gtest_discover_tests(color_tests)
gtest_discover_tests(ppm_tests)
