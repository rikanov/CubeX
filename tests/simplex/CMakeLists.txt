#Axis
add_executable( test_axis test_axis.cpp )
target_link_libraries( test_axis PRIVATE cubex_algebra )
add_test( NAME Axis COMMAND test_axis )

#Turn
add_executable( test_turn test_turn.cpp )
target_link_libraries( test_turn PRIVATE cubex_algebra )
add_test( NAME Turn COMMAND test_turn )

#SpinLookUp
add_executable( test_spin_lookup test_spin_lookup.cpp )
target_link_libraries( test_spin_lookup PRIVATE cubex_algebra )
add_test( NAME SpinLookUp COMMAND test_spin_lookup )

#Spin
add_executable( test_spin test_spin.cpp )
target_link_libraries( test_spin PRIVATE cubex_algebra )
add_test( NAME Spin COMMAND test_spin )

#Patch
add_executable( test_patch test_patch.cpp )
target_link_libraries( test_patch PRIVATE cubex_algebra )
add_test( NAME Patch COMMAND test_patch )
