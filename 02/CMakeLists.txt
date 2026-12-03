cmake_minimum_required(VERSION 4.0)

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 23)

project(aoc_02)

add_executable(aoc_02 main.cpp)
target_compile_definitions(aoc_02 PRIVATE INPUT_PATH="${CMAKE_CURRENT_SOURCE_DIR}/input")


add_executable(aoc_02_part_02 main_02.cpp)
target_compile_definitions(aoc_02_part_02 PRIVATE INPUT_PATH="${CMAKE_CURRENT_SOURCE_DIR}/input")
