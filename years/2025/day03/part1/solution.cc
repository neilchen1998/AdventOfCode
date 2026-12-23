#include "solution.hpp"

#include <algorithm>
#include <cstddef>
#include <fmt/core.h>
#include <iostream>
#include <string>

namespace
{
    int CalculateJoltageOne(std::string_view batteries)
    {
        auto first = std::max_element(batteries.begin(), batteries.end() - 1);
        auto second = std::max_element(first + 1, batteries.end());

        return (*first - '0') * 10 + (*second - '0');
    }
}

uint64_t SolvePartOne(std::istream& input)
{
    std::string line;
    uint64_t ret = 0;
    while (std::getline(input, line))
    {
        // fmt::println("Batteries: {}", line);
        ret += CalculateJoltageOne(line);
    }

    return ret;
}
