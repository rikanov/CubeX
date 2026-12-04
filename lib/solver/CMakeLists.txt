add_library(cubex_solver INTERFACE)
target_include_directories(cubex_solver INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(cubex_solver INTERFACE cubex_spatial)
