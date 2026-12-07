# Case 1: Static A.
# A_STATIC.lib still contains an unresolved reference to B_Add.
# Therefore the final EXE must also link B.lib.
add_executable(main_static main.cpp)

if(DEMO_OMIT_B_FOR_STATIC)
    # Deliberately incorrect: building main_static should fail with LNK2019.
    target_link_libraries(main_static PRIVATE A_STATIC)
else()
    target_link_libraries(main_static PRIVATE A_STATIC B)
endif()

# Case 2: Shared A.
# A_SHARED.dll has already linked B while it was being built.
# The EXE links A_SHARED's import library; B is statically included in A_SHARED.dll.
add_executable(main_shared main.cpp)
target_link_libraries(main_shared PRIVATE A_SHARED)
