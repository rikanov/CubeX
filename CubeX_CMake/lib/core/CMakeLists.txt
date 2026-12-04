add_library(cubex_core INTERFACE)
target_include_directories(cubex_core INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_features(cubex_core INTERFACE cxx_std_20)
# Temporary dependency of base.h.
target_link_libraries(cubex_core INTERFACE cubex_text_output)
