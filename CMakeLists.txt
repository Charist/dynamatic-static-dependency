cmake_minimum_required(VERSION 3.20)
project(CMakeStaticSharedLinkDemo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

option(DEMO_OMIT_B_FOR_STATIC
       "Intentionally omit B when linking main_static (expected link failure)" OFF)

add_subdirectory(B)
add_subdirectory(A)
add_subdirectory(main)
