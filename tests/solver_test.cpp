#include "sudoku/solver.hpp"

#include <catch2/catch_test_macros.hpp>

#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <vector>

using sudoku::Grid;

namespace
{

std::vector<std::filesystem::path> puzzle_files()
{
    std::vector<std::filesystem::path> files;
    for (const auto &entry : std::filesystem::recursive_directory_iterator(SUDOKU_PUZZLE_DIR))
    {
        if (entry.path().extension() == ".txt")
        {
            files.push_back(entry.path());
        }
    }
    return files;
}

Grid load(const std::filesystem::path &path)
{
    std::ifstream file(path);
    return Grid::parse(std::string(std::istreambuf_iterator<char>(file), {}));
}

bool keeps_givens(const Grid &puzzle, const Grid &solution)
{
    for (std::size_t row = 0; row < Grid::size; ++row)
    {
        for (std::size_t column = 0; column < Grid::size; ++column)
        {
            const int given = puzzle.at(row, column);
            if (given != 0 && given != solution.at(row, column))
            {
                return false;
            }
        }
    }
    return true;
}

} // namespace

TEST_CASE("Every sample puzzle has exactly one solution", "[solver]")
{
    const auto files = puzzle_files();
    REQUIRE_FALSE(files.empty());

    for (const auto &file : files)
    {
        DYNAMIC_SECTION(file.parent_path().filename().string() << '/' << file.filename().string())
        {
            const Grid puzzle = load(file);
            const auto solution = sudoku::solve(puzzle);
            REQUIRE(solution);
            CHECK(solution->is_complete());
            CHECK_FALSE(solution->has_conflicts());
            CHECK(keeps_givens(puzzle, *solution));
            CHECK(sudoku::has_unique_solution(puzzle));
        }
    }
}

TEST_CASE("A solved grid is its own solution", "[solver]")
{
    const auto solution = sudoku::solve(Grid{});
    REQUIRE(solution);
    CHECK(sudoku::solve(*solution) == solution);
    CHECK(sudoku::has_unique_solution(*solution));
}

TEST_CASE("Counting stops at the limit", "[solver]")
{
    CHECK(sudoku::count_solutions(Grid{}, 0) == 0);
    CHECK(sudoku::count_solutions(Grid{}, 1) == 1);
    CHECK(sudoku::count_solutions(Grid{}, 100) == 100);
    CHECK_FALSE(sudoku::has_unique_solution(Grid{}));
}

TEST_CASE("Repeated givens have no solution", "[solver]")
{
    Grid grid;
    grid.set(0, 0, 5);
    grid.set(0, 1, 5);
    CHECK_FALSE(sudoku::solve(grid));
    CHECK(sudoku::count_solutions(grid, 2) == 0);
}

TEST_CASE("A cell with no possible digit means no solution", "[solver]")
{
    // The last cell of row 0 needs a 9, but its column already has one.
    Grid grid = Grid::parse("12345678." + std::string(72, '.'));
    grid.set(3, 8, 9);
    REQUIRE_FALSE(grid.has_conflicts());
    CHECK_FALSE(sudoku::solve(grid));
}
