#include "theater.hpp"

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "grid_geometry.hpp"

uint64_t FindRectangleArea(const Position& a, const Position& b)
{
    std::size_t deltaX = (a.x > b.x) ? (a.x - b.x) : (b.x - a.x);
    std::size_t deltaY = (a.y > b.y) ? (a.y - b.y) : (b.y - a.y);

    return (deltaX + 1) * (deltaY + 1);
}

std::vector<Position> GetAllPositions(std::istream& input)
{
    std::vector<Position> pts;
    char comma = ',';
    size_t x, y;
    while (input >> x >> comma >> y)
    {
        pts.emplace_back(x, y);
    }

    if (!input.eof())
    {
        throw std::runtime_error("Invalid input format");
    }

    return pts;
}
