#pragma once

#include "sudoku/grid.hpp"

#include <array>
#include <cstddef>

namespace sudoku::detail
{

/// A unit is a row, a column or a box: nine cells that must hold nine different digits.
/// Cells are identified by their index, row * 9 + column.
using Unit = std::array<std::size_t, Grid::size>;

inline constexpr std::size_t unit_count = 3 * Grid::size;

/// Every unit: rows first, then columns, then boxes.
inline constexpr std::array<Unit, unit_count> units = []
{
    std::array<Unit, unit_count> result{};
    for (std::size_t i = 0; i < Grid::size; ++i)
    {
        for (std::size_t j = 0; j < Grid::size; ++j)
        {
            result[i][j] = i * Grid::size + j;
            result[Grid::size + i][j] = j * Grid::size + i;

            const std::size_t row = i / 3 * 3 + j / 3;
            const std::size_t column = i % 3 * 3 + j % 3;
            result[2 * Grid::size + i][j] = row * Grid::size + column;
        }
    }
    return result;
}();

/// The units that contain a given cell: its row, column and box, as indices into `units`.
constexpr std::array<std::size_t, 3> units_of(std::size_t cell)
{
    const std::size_t row = cell / Grid::size;
    const std::size_t column = cell % Grid::size;
    return {row, Grid::size + column, 2 * Grid::size + row / 3 * 3 + column / 3};
}

} // namespace sudoku::detail
