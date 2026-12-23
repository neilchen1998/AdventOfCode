#pragma once

#include <cstddef>
#include <cstdlib>
#include <fmt/core.h>
#include <fmt/ranges.h>

#include "grid_geometry.hpp"

uint64_t FindShortestPath(const GridMap& map, const Point& start, const Point& goal);
