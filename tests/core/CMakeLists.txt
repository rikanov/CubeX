#Base functions
add_executable( test_base test_base.cpp )
target_link_libraries( test_base PRIVATE cubex_algebra )
add_test( NAME Base COMMAND test_base )

#Permutation
add_executable( test_perm3 test_perm3.cpp )
target_link_libraries( test_perm3 PRIVATE cubex_algebra )
add_test( NAME Perm3 COMMAND test_perm3 )

#Binomial
add_executable( test_binom test_binom.cpp )
target_link_libraries( test_binom PRIVATE cubex_core )
add_test( NAME Binom COMMAND test_binom )

# BitSet
add_executable( test_bitset test_bitset.cpp )
target_link_libraries( test_bitset PRIVATE cubex_core )
add_test( NAME BitSet COMMAND test_bitset )

# Factorial encoding
add_executable( test_factorial test_factorial.cpp )
target_link_libraries( test_factorial PRIVATE cubex_core )
add_test( NAME Factorial COMMAND test_factorial )
