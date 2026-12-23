#include "solution.hpp"

#include <algorithm>
#include <cassert>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <fmt/core.h>
#include <fmt/ranges.h>
#include <iostream>
#include <ranges>
#include <string>
#include <unordered_set>
#include <vector>

std::uint64_t SolvePartOne(std::istream& input)
{
    std::uint64_t ret = 0;
    std::vector<std::string> map;

    std::string line;
    while (std::getline(input, line))
    {
        line.erase(std::remove(line.begin(), line.end(), '\0'), line.end()); // removes the null terminator at the end
        map.push_back(line);
    }

    // fmt::println("Map (first five lines): {}", map | std::views::take(5));

    size_t startPos = map.front().find('S');

    // fmt::println("Tachyon starts at: {}", startPos);

    std::unordered_set<size_t> curPositions {startPos};

    for (const std::string& row : map | std::views::drop(1))
    {
        std::unordered_set<size_t> nextPositions {curPositions};
        for (size_t i = 0; i < row.length(); ++i)
        {
            // Check if there are both a splitter and a ray of tachyon
            if (row[i] == '^' && curPositions.find(i) != curPositions.end())
            {
                // Make sure the left tachyon is within bound
                if (size_t left = i - 1; left < row.length())
                {
                    nextPositions.insert(left);
                }

                // Make sure the right tachyon is within bound
                if (size_t right = i + 1; right < row.length())
                {
                    nextPositions.insert(right);
                }

                ++ret;

                // Remove the ray of tachyon
                nextPositions.erase(i);
            }
        }

        curPositions = nextPositions;

        // fmt::println("Row: {}", curPositions);
    }

    return ret;
}
