#include "solution.hpp"

#include <filesystem>
#include <fmt/core.h>
#include <fstream>

int main()
{
    const std::filesystem::path input_path = "inputs/2026/day01.txt";

    std::ifstream file{input_path};

    if (!file)
    {
        fmt::println(stderr, "Error: Could not open '{}'",
                     input_path.string());
        return 1;
    }

    fmt::println("Answer: {}", SolvePartTwo(file));

    return 0;
}
