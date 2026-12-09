add_executable( test_layers test_layers.cpp )
target_link_libraries( test_layers PRIVATE cubex_spatial )
add_test( NAME Layers COMMAND test_layers )
