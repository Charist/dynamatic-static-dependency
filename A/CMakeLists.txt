# Static A:
# Compile a.cpp and package the resulting object into A_STATIC.lib.
# It intentionally does NOT link B here.
add_library(A_STATIC STATIC a.cpp)

target_include_directories(A_STATIC
    PUBLIC  ${CMAKE_CURRENT_SOURCE_DIR}
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/../B
)

# Shared A:
# A_SHARED.dll must resolve B_Add while the DLL is being linked,
# so it links against B (B.lib) here.
add_library(A_SHARED SHARED a.cpp)

target_compile_definitions(A_SHARED
    PUBLIC  A_SHARED_BUILD
    PRIVATE A_EXPORTS
)

target_include_directories(A_SHARED PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(A_SHARED PRIVATE B)
