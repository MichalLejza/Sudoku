add_library(sudoku grid.cpp solver.cpp)
add_library(sudoku::sudoku ALIAS sudoku)

target_compile_features(sudoku PUBLIC cxx_std_20)
set_target_properties(sudoku PROPERTIES CXX_EXTENSIONS OFF)
target_include_directories(sudoku PUBLIC ${PROJECT_SOURCE_DIR}/include)
target_link_libraries(sudoku PRIVATE sudoku_options)
