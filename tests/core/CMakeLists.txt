#Base functions
add_executable( test_base test_base.cpp ) target_link_libraries( test_base PRIVATE cubex_algebra )
    add_test( NAME Base COMMAND test_base )

#Permutation
        add_executable( test_perm3 test_perm3.cpp ) target_link_libraries( test_perm3 PRIVATE cubex_algebra )
            add_test( NAME Perm3 COMMAND test_perm3 )
