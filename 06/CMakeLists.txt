cmake_minimum_required(VERSION 4.0)

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 23)

project(aoc_06)

add_executable(aoc_06 main.cpp)
add_executable(aoc_06_02 main_02.cpp)
target_compile_definitions(aoc_06 PRIVATE INPUT_PATH="${CMAKE_CURRENT_SOURCE_DIR}/input")
target_compile_definitions(aoc_06_02 PRIVATE INPUT_PATH="${CMAKE_CURRENT_SOURCE_DIR}/input")

# --- Tests (GoogleTest) ---
include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(googletest)

enable_testing()
