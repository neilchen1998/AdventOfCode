#include "solution.hpp"

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <fmt/core.h>
#include <fmt/ranges.h>
#include <iostream>
#include <string>
#include <vector>

#include "grid_geometry.hpp"
#include "square.hpp"

std::uint64_t SolvePartOne(std::istream& input)
{
    std::uint64_t ret = 0;
    std::vector<std::string> map;

    std::string line;
    while (std::getline(input, line))
        map.push_back(line);

    for (size_t i = 0; i < map.size(); ++i)
    {
        for (size_t j = 0; j < map[i].length(); ++j)
        {
            // Maximum possible square size from this position.
            const size_t maxLen = std::min(
                map.size() - 1 - i,
                map[i].length() - 1 - j
            );

            for (size_t len = 1; len <= maxLen; ++len)
            {
                if (IsSquare(map, {i, j}, len))
                    ++ret;
            }
        }
    }

    return ret;
}
