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
#include "junction.hpp"

uint64_t SolvePartOne(std::istream& input, size_t k)
{
    std::vector<Position3D> boxes = ReadBoxes(input);
    const size_t N = boxes.size();

    std::vector<PairDistance> firstKPairs = FindClosestKPairs(boxes, k);

    // fmt::println("First five closest pairs: {}", firstKPairs | std::views::take(5));

    std::vector<size_t> heads(N);
    for (size_t i = 0; i < N; ++i)
    {
        heads[i] = i;
    }

    auto group = [&heads](size_t a, size_t b) mutable {
        // Find the head of a
        size_t headA = heads[a];
        size_t headB = heads[b];

        for (auto& head : heads)
        {
            if (head == headB)
            {
                head = headA;
            }
        }
    };

    for (const auto [i, j, _] : firstKPairs | std::views::take(k))
    {
        group(i, j);
    }

    // fmt::println("First five element's heads: {}", heads | std::views::take(5));
    // fmt::println("First five element's heads: {}", heads);

    std::vector<size_t> cnts(N, 0);
    for (const auto& head : heads)
    {
        ++cnts[head];
    }

    // We only care about the top three pairs
    std::partial_sort(cnts.begin(), cnts.begin() + 3, cnts.end(), std::greater<> {});

    return std::accumulate(cnts.begin(), cnts.begin() + 3, std::uint64_t {1}, std::multiplies<std::uint64_t> {});
}
