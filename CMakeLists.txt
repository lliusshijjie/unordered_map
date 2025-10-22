cmake_minimum_required(VERSION 3.10)

# Project name
project(unordered_map)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add executables
add_executable(test_unordered_map test.cc)
add_executable(example example.cc)
add_executable(benchmark benchmark.cc)

if(MSVC)
    target_compile_options(test_unordered_map PRIVATE /W4)
    target_compile_options(benchmark PRIVATE /W4)
    target_compile_options(example PRIVATE /W4)
else()
    target_compile_options(test_unordered_map PRIVATE -Wall -Wextra)
    target_compile_options(benchmark PRIVATE -Wall -Wextra)
    target_compile_options(example PRIVATE -Wall -Wextra)
endif()