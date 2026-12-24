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

#include "junction.hpp"
#include "grid_union.hpp"

std::uint64_t SolvePartTwo(std::istream& input)
{
    std::vector<Position3D> boxes = ReadBoxes(input);
    const size_t N = boxes.size();

    // We need all the pairs
    size_t k = N * (N - 1) / 2;
    std::vector<PairDistance> pairs = FindClosestKPairs(boxes, k);

    DSU dsu(N);

    for (const auto& [i, j, _] : pairs)
    {
        if (dsu.Union(i, j))
        {
            if (dsu.N == 1)
            {
                return static_cast<std::uint64_t>(boxes[i].x) * static_cast<std::uint64_t>(boxes[j].x);
            }
        }
    }

    return 0;
}
