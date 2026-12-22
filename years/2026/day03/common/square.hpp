#pragma once

#include <cassert>
#include <cstddef>
#include <string>
#include <vector>

#include "grid_geometry.hpp"

bool IsSquare(const std::vector<std::string>& map, const Position& topLeftPos, size_t len);

size_t IsRotatedSquare(const std::vector<std::string>& map, std::unordered_set<Square, SquareHash>& cache, const Position& posA,
                       const Position& posB);
