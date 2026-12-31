cmake_minimum_required(VERSION 3.25)
project(sudoku VERSION 0.1.0 DESCRIPTION "Sudoku solver" LANGUAGES CXX)

option(SUDOKU_BUILD_TESTS "Build the unit tests" ${PROJECT_IS_TOP_LEVEL})
option(SUDOKU_WARNINGS_AS_ERRORS "Treat compiler warnings as errors" OFF)
option(SUDOKU_ENABLE_SANITIZERS "Build with AddressSanitizer and UBSan" OFF)

include(cmake/ProjectOptions.cmake)

add_subdirectory(src)
add_subdirectory(apps)

if(SUDOKU_BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()
