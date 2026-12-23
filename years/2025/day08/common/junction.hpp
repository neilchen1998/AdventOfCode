#pragma once

#include <charconv>
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

#include "grid_geometry.hpp"

struct PairDistance
{
    size_t i;
    size_t j;

    size_t distSq;

    bool operator<(const PairDistance& other) const
    {
        // Compare by distSq, then i, then j
        return std::tie(distSq, i, j) < std::tie(other.distSq, other.i, other.j);
    }
};

std::vector<Position3D> ReadBoxes(std::istream& input);

std::vector<PairDistance> FindClosestKPairs(const std::vector<Position3D>& pts, size_t k);
