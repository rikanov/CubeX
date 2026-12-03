cmake_minimum_required(VERSION 3.16)

project(CubeX
    VERSION 0.1.0
    DESCRIPTION "Algebraic Rubik's Cube solving framework"
    LANGUAGES CXX
)

# C++ standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# External libraries
find_package(OpenGL REQUIRED)
find_package(glfw3 3.3 REQUIRED)

# Include directories
include_directories(
    simplex/include
    cube_rotations
    cube_parts
    core/include
    CLi/include
    3Dview/include
)

# Internal libraries
add_subdirectory(CLi)
add_subdirectory(simplex)
add_subdirectory(3Dview)

# Main executable
add_executable(cubex main.cpp)

target_link_libraries(cubex PRIVATE
    simplex
    cli
    glfw
    OpenGL::GL
    cubex_view
)

# Installation
install(TARGETS cubex RUNTIME DESTINATION bin)
