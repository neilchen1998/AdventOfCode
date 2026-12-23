#include "junction.hpp"

#include <algorithm>
#include <cstdarg>
#include <cstddef>
#include <fmt/core.h>
#include <fmt/ranges.h>
#include <iostream>
#include <istream>
#include <queue>
#include <vector>

#include "grid_geometry.hpp"

std::vector<Position3D> ReadBoxes(std::istream& input)
{
    std::vector<Position3D> boxes;

    char comma = ',';
    size_t x, y, z;
    while (input >> x >> comma >> y >> comma >> z)
    {
        boxes.emplace_back(x, y, z);
    }

    if (!input.eof())
    {
        throw std::runtime_error("Invalid input format");
    }

    return boxes;
}

std::vector<PairDistance> FindClosestKPairs(const std::vector<Position3D>& pts, size_t k)
{
    auto cmp = [](const PairDistance& a, const PairDistance& b) { return a.distSq < b.distSq; };
    std::priority_queue<PairDistance, std::vector<PairDistance>, decltype(cmp)> closest(cmp);

    size_t N = pts.size();

    for (size_t i = 0; i < N - 1; ++i)
    {
        for (size_t j = i + 1; j < N; ++j)
        {
            PairDistance pair {i, j, pts[i].DistanceSquare(pts[j])};

            if (closest.size() < k)
            {
                closest.push(pair);
            }
            else if (pair < closest.top())
            {
                closest.pop();
                closest.push(pair);
            }
        }
    }

    std::vector<PairDistance> ret;
    ret.reserve(k);

    while (ret.size() < k)
    {
        ret.push_back(closest.top());
        closest.pop();
    }

    // Sine the top of the priority queue is the largest value, we need to reverse the vector
    // such that the closest pair is at the front
    std::reverse(ret.begin(), ret.end());

    return ret;
}
