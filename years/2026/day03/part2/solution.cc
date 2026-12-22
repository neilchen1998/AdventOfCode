#include "solution.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <compare>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <fmt/core.h>
#include <fmt/ranges.h>
#include <fstream>
#include <functional>
#include <iostream>
#include <optional>
#include <ranges>
#include <sstream>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

#include "grid_geometry.hpp"
#include "square.hpp"

std::uint64_t SolvePartTwo(std::istream& input)
{
    std::uint64_t ret = 0;
    std::vector<std::string> map;
    std::vector<Position> marks;
    std::unordered_set<Square, SquareHash> cache;

    std::string line;
    while (std::getline(input, line))
    {
        if (!line.empty())
        {
            map.push_back(std::move(line));
        }
    }

    // fmt::println("Map (first five lines): {}", map | std::views::take(5));

    // Insert all '#' into a vector
    for (size_t i = 0; i < map.size(); ++i)
    {
        for (size_t j = 0; j < map[i].length(); ++j)
        {
            if (map[i][j] == '#')
            {
                marks.emplace_back(i, j);
            }
        }
    }

    // fmt::println("Marks (first five): {}", marks | std::views::take(5));

    // Loop through all marks by grabbing two marks at a time
    // calculate the two possible posiitons and see if they are both '#'
    for (size_t i = 0; i < marks.size() - 1; ++i)
    {
        for (size_t j = i + 1; j < marks.size(); ++j)
        {
            ret += IsRotatedSquare(map, cache, marks[i], marks[j]);
        }
    }

    return ret;
}
