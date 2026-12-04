add_library(cubex_rotations INTERFACE)
target_include_directories(cubex_rotations INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}")
target_link_libraries(cubex_rotations INTERFACE cubex_algebra)
