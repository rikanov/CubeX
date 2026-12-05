add_executable(test_axis test_axis.cpp)

target_link_libraries(test_axis PRIVATE cubex_algebra)

add_test(NAME Axis COMMAND test_axis)
