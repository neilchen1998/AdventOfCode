#pragma once

#include <cstdint>
#include <iostream>
#include <vector>

#include "grid_geometry.hpp"

uint64_t FindRectangleArea(const Position& a, const Position& b);

std::vector<Position> GetAllPositions(std::istream& input);
