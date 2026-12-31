#include "sudoku/solver.hpp"

#include "units.hpp"

#include <array>
#include <bit>
#include <cstdint>

namespace sudoku
{

namespace
{

/// A set of digits: bit 0 stands for 1, bit 8 for 9.
using DigitSet = std::uint32_t;

constexpr DigitSet all_digits = 0b1'1111'1111;

constexpr DigitSet set_of(int digit)
{
    return DigitSet{1} << static_cast<unsigned>(digit - 1);
}

constexpr int lowest_digit(DigitSet digits)
{
    return std::countr_zero(digits) + 1;
}

/// A partly solved puzzle plus the digits still possible in each empty cell.
/// It is a plain value, so trying a guess is just making a copy.
class State
{
public:
    State() { candidates_.fill(all_digits); }

    [[nodiscard]] const Grid &grid() const { return grid_; }

    [[nodiscard]] DigitSet candidates(std::size_t cell) const { return candidates_[cell]; }

    /// Fills a cell. Returns false if that leaves some other cell with no options.
    bool place(std::size_t cell, int digit)
    {
        grid_.set(cell / Grid::size, cell % Grid::size, digit);
        candidates_[cell] = 0;
        for (const std::size_t unit : detail::units_of(cell))
        {
            for (const std::size_t peer : detail::units[unit])
            {
                candidates_[peer] &= ~set_of(digit);
                if (candidates_[peer] == 0 && is_empty(peer))
                {
                    return false;
                }
            }
        }
        return true;
    }

    /// Fills every cell that follows by simple logic. Returns false on a contradiction.
    bool propagate()
    {
        bool changed = true;
        while (changed)
        {
            changed = false;
            if (!fill_naked_singles(changed) || !fill_hidden_singles(changed))
            {
                return false;
            }
        }
        return true;
    }

    /// The empty cell with the fewest options, or nothing if the grid is full.
    [[nodiscard]] std::optional<std::size_t> most_constrained_cell() const
    {
        std::optional<std::size_t> best;
        int fewest = Grid::size + 1;
        for (std::size_t cell = 0; cell < Grid::cell_count; ++cell)
        {
            const int options = std::popcount(candidates_[cell]);
            if (is_empty(cell) && options < fewest)
            {
                best = cell;
                fewest = options;
            }
        }
        return best;
    }

private:
    [[nodiscard]] bool is_empty(std::size_t cell) const
    {
        return grid_.at(cell / Grid::size, cell % Grid::size) == 0;
    }

    /// Naked single: only one digit fits in the cell.
    bool fill_naked_singles(bool &changed)
    {
        for (std::size_t cell = 0; cell < Grid::cell_count; ++cell)
        {
            if (std::has_single_bit(candidates_[cell]))
            {
                if (!place(cell, lowest_digit(candidates_[cell])))
                {
                    return false;
                }
                changed = true;
            }
        }
        return true;
    }

    /// Hidden single: the digit fits in only one cell of a row, column or box.
    bool fill_hidden_singles(bool &changed)
    {
        for (const detail::Unit &unit : detail::units)
        {
            DigitSet once = 0;
            DigitSet repeated = 0;
            for (const std::size_t cell : unit)
            {
                repeated |= once & candidates_[cell];
                once |= candidates_[cell];
            }

            const DigitSet hidden = once & ~repeated;
            for (const std::size_t cell : unit)
            {
                const DigitSet found = candidates_[cell] & hidden;
                if (found == 0)
                {
                    continue;
                }
                // Two digits that both need this cell cannot both have it.
                if (!std::has_single_bit(found) || !place(cell, lowest_digit(found)))
                {
                    return false;
                }
                changed = true;
            }
        }
        return true;
    }

    Grid grid_;
    std::array<DigitSet, Grid::cell_count> candidates_{};
};

/// The state described by the puzzle's givens, or nothing if they already contradict each other.
std::optional<State> initial_state(const Grid &puzzle)
{
    if (puzzle.has_conflicts())
    {
        return std::nullopt;
    }
    State state;
    for (std::size_t cell = 0; cell < Grid::cell_count; ++cell)
    {
        const int digit = puzzle.at(cell / Grid::size, cell % Grid::size);
        if (digit != 0 && !state.place(cell, digit))
        {
            return std::nullopt;
        }
    }
    return state;
}

struct SearchResult
{
    int count = 0;
    std::optional<Grid> first;
};

/// Logic first, then guess in the cell with the fewest options. Stops at `limit` solutions.
void search(State state, int limit, SearchResult &result)
{
    if (!state.propagate())
    {
        return;
    }
    const std::optional<std::size_t> cell = state.most_constrained_cell();
    if (!cell)
    {
        if (result.count++ == 0)
        {
            result.first = state.grid();
        }
        return;
    }
    for (DigitSet left = state.candidates(*cell); left != 0 && result.count < limit;
         left &= left - 1)
    {
        State guess = state;
        if (guess.place(*cell, lowest_digit(left)))
        {
            search(guess, limit, result);
        }
    }
}

SearchResult find_solutions(const Grid &puzzle, int limit)
{
    SearchResult result;
    const std::optional<State> state = initial_state(puzzle);
    if (state && limit > 0)
    {
        search(*state, limit, result);
    }
    return result;
}

} // namespace

std::optional<Grid> solve(const Grid &puzzle)
{
    return find_solutions(puzzle, 1).first;
}

int count_solutions(const Grid &puzzle, int limit)
{
    return find_solutions(puzzle, limit).count;
}

bool has_unique_solution(const Grid &puzzle)
{
    return count_solutions(puzzle, 2) == 1;
}

} // namespace sudoku
