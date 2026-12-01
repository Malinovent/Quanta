cmake_minimum_required(VERSION 3.24)

project(Quanta
    VERSION 0.1.0
    DESCRIPTION "A learning game engine: pixel sim to 3D voxel world"
    LANGUAGES CXX)

# C++20 for everyone, no compiler-specific extensions.
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Put every .exe (and later .dll) in one folder so they find each other.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

# Strict warnings, applied to our own targets only (not third-party code).
add_library(quanta_warnings INTERFACE)
if(MSVC)
    target_compile_options(quanta_warnings INTERFACE /W4 /permissive- /utf-8)
else()
    target_compile_options(quanta_warnings INTERFACE -Wall -Wextra -Wpedantic)
endif()

add_subdirectory(engine)
add_subdirectory(sandbox)
