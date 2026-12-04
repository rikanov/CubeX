add_library(cubex_core INTERFACE)
target_include_directories(cubex_core INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_features(cubex_core INTERFACE cxx_std_20)
