#include "solution.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <fmt/core.h>
#include <fmt/ranges.h>
#include <fstream>
#include <iostream>
#include <limits>
#include <ranges>
#include <span>
#include <sstream>
#include <string>
#include <vector>

#include "ingredient.hpp"

uint64_t SolvePartOne(std::istream& input)
{
    uint64_t ret = 0;
    const auto& [organizedRanges, queries] = ReadIngredients(input);
    for (uint64_t query : queries)
    {
        // Find the first interval such that the first element is strictly greater than the query
        auto upper = std::ranges::upper_bound(organizedRanges, query, std::ranges::less {}, &Interval::first);
        if (upper == organizedRanges.begin())
        {
            continue;
        }

        // We need to find the previous range and see if query is greater than the second element
        if (const auto& candidate = *std::prev(upper); query <= candidate.second)
        {
            ++ret;
        }
    }

    return ret;
}
