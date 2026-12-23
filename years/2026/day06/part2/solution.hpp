#pragma once

#include <array>

#include <cstddef>
#include <cstdint>
#include <istream>
#include <string>

#include "network_graph.hpp"

Point SolvePartTwo(std::istream& input, const std::array<Point, 3>& knowns, size_t target = 2026);
