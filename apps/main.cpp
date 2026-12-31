#include "sudoku/solver.hpp"

#include <cstdlib>
#include <exception>
#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <string_view>

namespace
{

constexpr int usage_error = 2;

sudoku::Grid read_grid(const std::string &path)
{
    std::ifstream file(path);
    if (!file)
    {
        throw std::runtime_error("cannot open " + path);
    }
    const std::string text(std::istreambuf_iterator<char>(file), {});
    return sudoku::Grid::parse(text);
}

int solve_file(const std::string &path)
{
    const sudoku::Grid puzzle = read_grid(path);
    if (puzzle.has_conflicts())
    {
        std::cerr << "error: a digit is repeated in a row, column or box\n";
        return EXIT_FAILURE;
    }
    const auto solution = sudoku::solve(puzzle);
    if (!solution)
    {
        std::cerr << "error: this puzzle has no solution\n";
        return EXIT_FAILURE;
    }
    std::cout << solution->to_string();
    if (!sudoku::has_unique_solution(puzzle))
    {
        std::cerr << "note: this puzzle has more than one solution\n";
    }
    return EXIT_SUCCESS;
}

} // namespace

int main(int argc, char *argv[])
{
    try
    {
        if (argc == 3 && std::string_view(argv[1]) == "solve")
        {
            return solve_file(argv[2]);
        }
        std::cerr << "Usage: sudoku solve <file>\n";
        return usage_error;
    }
    catch (const std::exception &error)
    {
        std::cerr << "error: " << error.what() << '\n';
        return EXIT_FAILURE;
    }
}
