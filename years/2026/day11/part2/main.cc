#include <filesystem>
#include <fmt/core.h>
#include <fstream>

#include "solution.hpp"

int main()
{
    const std::filesystem::path input_path = "inputs/2026/day11.txt";

    std::ifstream file {input_path};

    if (!file)
    {
        fmt::println(stderr, "Error: Could not open '{}'", input_path.string());
        return 1;
    }

    fmt::println("Answer: {}", SolvePartTwo(file));

    return 0;
}
