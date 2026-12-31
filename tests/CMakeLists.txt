include(FetchContent)
FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.16.1
    GIT_SHALLOW TRUE
    SYSTEM
    FIND_PACKAGE_ARGS 3)
FetchContent_MakeAvailable(Catch2)

add_executable(sudoku_tests grid_test.cpp solver_test.cpp)
set_target_properties(sudoku_tests PROPERTIES CXX_EXTENSIONS OFF)
target_link_libraries(sudoku_tests PRIVATE sudoku::sudoku sudoku_options Catch2::Catch2WithMain)
target_compile_definitions(sudoku_tests PRIVATE
    SUDOKU_PUZZLE_DIR="${PROJECT_SOURCE_DIR}/puzzles")

include(Catch)
catch_discover_tests(sudoku_tests)

# Run the real program too, not just the library behind it.
add_test(NAME cli.solves_a_puzzle
    COMMAND sudoku_cli solve ${PROJECT_SOURCE_DIR}/puzzles/easy/01.txt)
add_test(NAME cli.reports_missing_file COMMAND sudoku_cli solve no-such-file.txt)
set_tests_properties(cli.reports_missing_file PROPERTIES
    PASS_REGULAR_EXPRESSION "cannot open no-such-file.txt")
add_test(NAME cli.prints_usage COMMAND sudoku_cli)
set_tests_properties(cli.prints_usage PROPERTIES PASS_REGULAR_EXPRESSION "Usage:")
