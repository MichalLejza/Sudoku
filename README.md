# Sudoku

A Sudoku solver written in C++20. It fills in everything it can by logic, then guesses in the
cell with the fewest options, and tells you if a puzzle has no solution or more than one.

![Sudoku](https://github.com/MichalLejza/Sudoku/assets/101932740/822bd6d4-38eb-4e0a-8311-9cd38be7773d)

## Build and run

You need CMake 3.25 or newer, Ninja, and a C++20 compiler.

```sh
cmake --preset release
cmake --build --preset release
./build/release/apps/sudoku solve puzzles/master/03.txt
```

The first configure downloads [Catch2](https://github.com/catchorg/Catch2) for the tests, unless
it is already installed. Add `-DSUDOKU_BUILD_TESTS=OFF` to skip it.

## Puzzle files

A puzzle is a text file with 81 cells, read row by row. `0` or `.` is an empty cell, and spaces
and line breaks are ignored. The samples in `puzzles/` come from <https://sudoku.com>.

## Development

```sh
cmake --preset debug && cmake --build --preset debug && ctest --preset debug
```

Use the `sanitize` preset to run the same tests with AddressSanitizer and UBSan.

| Folder            | Contents                                   |
|-------------------|--------------------------------------------|
| `include/sudoku/` | Public headers of the `sudoku` library     |
| `src/`            | Library implementation                     |
| `apps/`           | The command-line program                   |
| `tests/`          | Unit tests                                 |
| `puzzles/`        | Sample puzzles, also used by the tests     |
