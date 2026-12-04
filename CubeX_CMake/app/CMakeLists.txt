add_subdirectory(3Dview)
# Temporary adapter for consumers of cframework.h.
add_library(cubex_framework INTERFACE)
target_link_libraries(cubex_framework INTERFACE cubex_spatial cubex_view)
add_executable(cubex main.cpp)
target_include_directories(cubex PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_link_libraries(cubex PRIVATE cubex_strategy cubex_cli cubex_framework)
install(TARGETS cubex RUNTIME DESTINATION bin)
