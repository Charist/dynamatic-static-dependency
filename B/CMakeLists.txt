add_library(B STATIC b.cpp)

target_include_directories(B PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
