#include "solution.hpp"

#include <algorithm>
#include <cassert>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <fmt/core.h>
#include <fmt/ranges.h>
#include <iostream>
#include <numeric>
#include <ranges>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

std::uint64_t SolvePartTwo(std::istream& input)
{
    std::vector<std::string> map;

    std::string line;
    while (std::getline(input, line))
    {
        line.erase(std::remove(line.begin(), line.end(), '\0'),
                   line.end()); // removes the null terminator at the end
        map.push_back(line);
    }

    size_t startPos = map.front().find('S');

    // fmt::println("Tachyon starts at: {}", startPos);

    std::vector<std::uint64_t> curTimeline(map.front().length(), 0);
    curTimeline[startPos] = 1;

    for (const std::string& row : map | std::views::drop(1))
    {
        std::vector<std::uint64_t> nextTimeline(map.front().length(), 0);

        for (size_t i = 0; i < row.length(); ++i)
        {
            // Check if there is at least one ray and a splitter
            if (curTimeline[i] > 0 && row[i] == '^')
            {
                // Make sure the left ray is within bound
                if (i > 0)
                {
                    nextTimeline[i - 1] += curTimeline[i];
                }

                // Make sure the right ray is within bound
                if (size_t right = i + 1; right < row.length())
                {
                    nextTimeline[right] += curTimeline[i];
                }
            }
            else if (curTimeline[i] > 0)
            {
                // There is no splitters but there is at least one ray
                // those rays just move to the next timeline
                nextTimeline[i] += curTimeline[i];
            }
        }

        std::swap(curTimeline, nextTimeline);
    }

    // Return the sum of all rays from all elements in the current timeline
    return std::accumulate(curTimeline.begin(), curTimeline.end(), std::uint64_t {0});
}
