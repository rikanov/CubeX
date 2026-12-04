add_library(cubex_spatial INTERFACE)
target_include_directories(cubex_spatial INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(cubex_spatial INTERFACE cubex_algebra cubex_rotations)
