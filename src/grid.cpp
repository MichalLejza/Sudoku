#include "sudoku/grid.hpp"

#include "units.hpp"

#include <algorithm>
#include <bitset>

namespace sudoku
{

namespace
{

std::size_t index_of(std::size_t row, std::size_t column)
{
    if (row >= Grid::size || column >= Grid::size)
    {
        throw std::out_of_range("cell is outside the grid");
    }
    return row * Grid::size + column;
}

bool is_space(char c)
{
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

} // namespace

Grid Grid::parse(std::string_view text)
{
    Grid grid;
    std::size_t count = 0;
    for (const char c : text)
    {
        if (is_space(c))
        {
            continue;
        }
        if (c != '.' && (c < '0' || c > '9'))
        {
            throw ParseError(std::string("unexpected character '") + c + "'");
        }
        if (count < cell_count)
        {
            grid.cells_[count] = static_cast<std::uint8_t>(c == '.' ? 0 : c - '0');
        }
        ++count;
    }
    if (count != cell_count)
    {
        throw ParseError("expected 81 cells but found " + std::to_string(count));
    }
    return grid;
}

int Grid::at(std::size_t row, std::size_t column) const
{
    return cells_[index_of(row, column)];
}

void Grid::set(std::size_t row, std::size_t column, int digit)
{
    if (digit < 0 || digit > 9)
    {
        throw std::invalid_argument("digit must be between 0 and 9");
    }
    cells_[index_of(row, column)] = static_cast<std::uint8_t>(digit);
}

bool Grid::is_complete() const
{
    return std::ranges::find(cells_, 0) == cells_.end();
}

bool Grid::has_conflicts() const
{
    return std::ranges::any_of(detail::units,
                               [this](const detail::Unit &unit)
                               {
                                   std::bitset<size + 1> seen;
                                   for (const std::size_t cell : unit)
                                   {
                                       const std::size_t digit = cells_[cell];
                                       if (digit != 0 && seen.test(digit))
                                       {
                                           return true;
                                       }
                                       seen.set(digit);
                                   }
                                   return false;
                               });
}

std::string Grid::to_string() const
{
    std::string text;
    text.reserve(2 * cell_count);
    for (std::size_t cell = 0; cell < cell_count; ++cell)
    {
        text += static_cast<char>('0' + cells_[cell]);
        text += (cell + 1) % size == 0 ? '\n' : ' ';
    }
    return text;
}

} // namespace sudoku
