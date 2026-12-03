find_package(OpenGL REQUIRED)
find_package(glfw3 3.3 REQUIRED)
add_library(cubex_view STATIC
    source/glwindow.cpp
    source/geometry.cpp
    source/camera.cpp
    source/glprogram.cpp
    source/simplexrenderer.cpp
    source/overlayrenderer.cpp
    source/rubikview.cpp
)
target_include_directories(cubex_view PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(cubex_view PUBLIC cxx_std_20)
target_link_libraries(cubex_view PRIVATE glfw OpenGL::GL)
