cmake_minimum_required(VERSION 3.16)

project(CubeX VERSION 0.1.0
    DESCRIPTION "Algebraic Rubik's Cube solving framework"
    LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

# Allow compile-time generation of large lookup tables.
if(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
    add_compile_options(-fconstexpr-steps=4194304)
endif()

add_subdirectory(lib)

include(CTest)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
