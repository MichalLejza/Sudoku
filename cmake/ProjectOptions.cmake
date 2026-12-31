# Compiler settings shared by this project's own targets. They are linked
# PRIVATE, so they never leak into code that merely uses the library.
add_library(sudoku_options INTERFACE)

if(MSVC)
    target_compile_options(sudoku_options INTERFACE /W4 /permissive-)
else()
    target_compile_options(sudoku_options INTERFACE
        -Wall -Wextra -Wpedantic -Wshadow -Wconversion -Wsign-conversion)
endif()

if(SUDOKU_WARNINGS_AS_ERRORS)
    target_compile_options(sudoku_options INTERFACE $<IF:$<CXX_COMPILER_ID:MSVC>,/WX,-Werror>)
endif()

if(SUDOKU_ENABLE_SANITIZERS)
    if(MSVC)
        message(FATAL_ERROR "SUDOKU_ENABLE_SANITIZERS supports GCC and Clang only")
    endif()
    target_compile_options(sudoku_options INTERFACE
        -fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer)
    target_link_options(sudoku_options INTERFACE -fsanitize=address,undefined)
endif()
