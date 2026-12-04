add_library(cubex_algebra STATIC
    source/axis.cpp
    source/spin.cpp
    source/turn.cpp
)
target_include_directories(cubex_algebra PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(cubex_algebra PUBLIC cubex_core)
