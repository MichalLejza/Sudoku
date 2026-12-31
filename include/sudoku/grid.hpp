#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <string_view>

namespace sudoku
{

/// Thrown when text cannot be read as a Sudoku grid.
class ParseError : public std::runtime_error
{
public:
    using std::runtime_error::runtime_error;
};

/// A 9x9 grid of digits. Rows and columns are numbered from 0, and 0 marks an empty cell.
///
/// A Grid may break the rules of Sudoku; use has_conflicts() to find out.
class Grid
{
public:
    static constexpr std::size_t size = 9;
    static constexpr std::size_t cell_count = size * size;

    /// Reads 81 cells, row by row. Whitespace is ignored; '0' and '.' both mean empty.
    /// Throws ParseError on any other character or a wrong number of cells.
    [[nodiscard]] static Grid parse(std::string_view text);

    /// Both throw std::out_of_range for a position outside the grid;
    /// set() throws std::invalid_argument for a digit outside 0-9.
    [[nodiscard]] int at(std::size_t row, std::size_t column) const;
    void set(std::size_t row, std::size_t column, int digit);

    [[nodiscard]] bool is_complete() const;

    /// True if a digit appears twice in a row, column or box.
    [[nodiscard]] bool has_conflicts() const;

    /// Nine lines of space-separated digits, which parse() can read back.
    [[nodiscard]] std::string to_string() const;

    friend bool operator==(const Grid &, const Grid &) = default;

private:
    std::array<std::uint8_t, cell_count> cells_{};
};

} // namespace sudoku
