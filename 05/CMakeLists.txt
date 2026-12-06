cmake_minimum_required(VERSION 4.0)

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 23)

project(aoc_05)

set(INSTRUCTION_HEADERS
        instructions/Instruction.h
        instructions/Append.h
        instructions/Backspace.h
        instructions/Divide.h
        instructions/Multiply.h
        instructions/Octal.h
        instructions/Replace.h
        instructions/Factory.h)

add_executable(aoc_05 main.cpp ${INSTRUCTION_HEADERS})
add_executable(aoc_05_02 main_02.cpp ${INSTRUCTION_HEADERS})
target_compile_definitions(aoc_05 PRIVATE INPUT_PATH="${CMAKE_CURRENT_SOURCE_DIR}/input")
target_compile_definitions(aoc_05_02 PRIVATE INPUT_PATH="${CMAKE_CURRENT_SOURCE_DIR}/input")

# --- Tests (GoogleTest) ---
include(FetchContent)
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
        DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(aoc_05_tests
        instructions/Append.test.cpp
        instructions/Backspace.test.cpp
        instructions/Divide.test.cpp
        instructions/Multiply.test.cpp
        instructions/Octal.test.cpp
        instructions/Replace.test.cpp
        instructions/Factory.test.cpp
        ${INSTRUCTION_HEADERS})
target_link_libraries(aoc_05_tests PRIVATE GTest::gtest_main)

include(GoogleTest)
gtest_discover_tests(aoc_05_tests)
