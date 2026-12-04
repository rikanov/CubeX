add_library(cubex_strategy INTERFACE)
target_include_directories(cubex_strategy INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(cubex_strategy INTERFACE cubex_solver)
