add_library(cubex_text_output STATIC source/text_output.cpp)
target_include_directories(cubex_text_output PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")

add_library(cubex_cli STATIC
    source/_intro_screen.cpp
    source/cli.cpp
    source/cube_output.cpp
    source/repl.cpp
    source/repl_autocomp.cpp
)
target_link_libraries(cubex_cli PUBLIC cubex_text_output cubex_spatial)
if(NOT WIN32)
    find_path(READLINE_INCLUDE_DIR NAMES readline/readline.h)
    find_library(READLINE_LIBRARY NAMES readline)
    if(NOT READLINE_INCLUDE_DIR OR NOT READLINE_LIBRARY)
        message(FATAL_ERROR "GNU Readline development files are required")
    endif()
    target_include_directories(cubex_cli PRIVATE "${READLINE_INCLUDE_DIR}")
    target_link_libraries(cubex_cli PRIVATE "${READLINE_LIBRARY}")
endif()
