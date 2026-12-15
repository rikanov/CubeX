add_executable( test_layers test_layers.cpp )
target_link_libraries( test_layers PRIVATE cubex_spatial )
add_test( NAME Layers COMMAND test_layers )

add_executable( test_cposition_lookup test_cposition_lookup.cpp )
target_link_libraries( test_cposition_lookup PRIVATE cubex_spatial )
add_test( NAME CPositionLookUp COMMAND test_cposition_lookup )

add_executable( test_cposition test_cposition.cpp )
target_link_libraries( test_cposition PRIVATE cubex_spatial )
add_test( NAME CPosition COMMAND test_cposition )

add_executable( test_crotation test_crotation.cpp )
target_link_libraries( test_crotation PRIVATE cubex_spatial )
add_test( NAME CRotation COMMAND test_crotation )

add_executable( test_corbit test_corbit.cpp )
target_link_libraries( test_corbit PRIVATE cubex_spatial )
add_test( NAME COrbit COMMAND test_corbit )

add_executable( test_layermap test_layermap.cpp )
target_link_libraries( test_layermap PRIVATE cubex_spatial )
add_test( NAME LayerMap COMMAND test_layermap )

add_executable( test_patch_rotation test_patch_rotation.cpp )
target_link_libraries( test_patch_rotation PRIVATE cubex_spatial )
add_test( NAME PatchRotation COMMAND test_patch_rotation )
