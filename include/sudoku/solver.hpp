#pragma once

#include "sudoku/grid.hpp"

#include <optional>

namespace sudoku
{

/// Returns a solution, or nothing if the puzzle has none.
/// If there are several solutions, which one is returned is unspecified.
[[nodiscard]] std::optional<Grid> solve(const Grid &puzzle);

/// Counts solutions, stopping at `limit`: an empty grid has about 6.7e21 of them.
[[nodiscard]] int count_solutions(const Grid &puzzle, int limit);

/// True for a proper Sudoku: exactly one solution.
[[nodiscard]] bool has_unique_solution(const Grid &puzzle);

} // namespace sudoku
