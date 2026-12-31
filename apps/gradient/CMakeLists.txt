add_executable(app main.cpp)
target_link_libraries(app PRIVATE rasterizer_core)


target_compile_definitions(app
PRIVATE RASTERIZER_SOURCE_DIR="${PROJECT_SOURCE_DIR}")
