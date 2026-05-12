cmake_minimum_required(VERSION 3.20)

project(simd_sim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(simd-sim
    src/main.cpp
    src/simulator.cpp
    src/parser.cpp
)

target_include_directories(simd-sim PRIVATE
    src
)

target_compile_options(simd-sim PRIVATE
    -Wall
    -Wextra
    -pedantic
)
