#include "solution.hpp"

#include <algorithm>
#include <cstdarg>
#include <cstddef>
#include <fmt/core.h>
#include <fmt/ranges.h>
#include <iostream>
#include <istream>
#include <numeric>
#include <vector>

#include "grid_geometry.hpp"
#include "theater.hpp"

uint64_t SolvePartOne(std::istream& input)
{
    std::uint64_t ret = 0;

    std::vector<Position> pts = GetAllPositions(input);

    // fmt::println("First five points: {}", pts | std::views::take(5));

    const size_t N = pts.size();

    for (size_t i = 0; i < (N - 1); ++i)
    {
        for (size_t j = i + 1; j < N; ++j)
        {
            uint64_t curVal = FindRectangleArea(pts[i], pts[j]);

            ret = std::max(curVal, ret);
        }
    }

    return ret;
}
