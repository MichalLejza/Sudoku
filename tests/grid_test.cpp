#include "sudoku/grid.hpp"

#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_exception.hpp>

#include <stdexcept>
#include <string>

using Catch::Matchers::Message;
using sudoku::Grid;
using sudoku::ParseError;

TEST_CASE("A new grid is empty", "[grid]")
{
    const Grid grid;
    CHECK(grid.at(0, 0) == 0);
    CHECK_FALSE(grid.is_complete());
    CHECK_FALSE(grid.has_conflicts());
}

TEST_CASE("Parsing reads cells row by row", "[grid]")
{
    const Grid grid = Grid::parse("12......." + std::string(71, '0') + "9");
    CHECK(grid.at(0, 0) == 1);
    CHECK(grid.at(0, 1) == 2);
    CHECK(grid.at(8, 8) == 9);
}

TEST_CASE("Printed grids can be parsed back", "[grid]")
{
    Grid grid;
    grid.set(0, 3, 7);
    grid.set(8, 0, 4);
    CHECK(Grid::parse(grid.to_string()) == grid);
}

TEST_CASE("Parsing rejects malformed text", "[grid]")
{
    CHECK_THROWS_MATCHES(Grid::parse(""), ParseError, Message("expected 81 cells but found 0"));
    CHECK_THROWS_MATCHES(Grid::parse(std::string(82, '0')), ParseError,
                         Message("expected 81 cells but found 82"));
    CHECK_THROWS_MATCHES(Grid::parse(std::string(80, '0') + "x"), ParseError,
                         Message("unexpected character 'x'"));
}

TEST_CASE("Cell access is range-checked", "[grid]")
{
    Grid grid;
    CHECK_THROWS_AS(grid.at(9, 0), std::out_of_range);
    CHECK_THROWS_AS(grid.at(0, 9), std::out_of_range);
    CHECK_THROWS_AS(grid.set(0, 0, 10), std::invalid_argument);
    CHECK_THROWS_AS(grid.set(0, 0, -1), std::invalid_argument);
}

TEST_CASE("Conflicts are found in rows, columns and boxes", "[grid]")
{
    Grid grid;
    grid.set(4, 4, 5);

    SECTION("row")
    {
        grid.set(4, 8, 5);
    }
    SECTION("column")
    {
        grid.set(0, 4, 5);
    }
    SECTION("box")
    {
        grid.set(3, 3, 5);
    }

    CHECK(grid.has_conflicts());
}

TEST_CASE("The same digit in unrelated cells is not a conflict", "[grid]")
{
    Grid grid;
    grid.set(4, 4, 5);
    grid.set(0, 0, 5);
    CHECK_FALSE(grid.has_conflicts());
}
