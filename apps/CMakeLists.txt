# The library already owns the target name "sudoku", so only the output file uses it.
add_executable(sudoku_cli main.cpp)
set_target_properties(sudoku_cli PROPERTIES OUTPUT_NAME sudoku CXX_EXTENSIONS OFF)
target_link_libraries(sudoku_cli PRIVATE sudoku::sudoku sudoku_options)
