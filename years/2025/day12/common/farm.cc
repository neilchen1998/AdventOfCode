#include "farm.hpp"

#include <algorithm>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <fmt/core.h>
#include <fmt/ranges.h>
#include <iostream>
#include <istream>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "grid_geometry.hpp"

Shape::Shape(const std::vector<std::pair<size_t, size_t>>& pts)
{
    for (auto [r, c] : pts)
    {
        _pts.push_back({r, c});
    }

    Normalize();

    CalculateDimension();
}

void Shape::Normalize()
{
    size_t minRow = std::numeric_limits<std::size_t>::max();
    size_t minCol = std::numeric_limits<std::size_t>::max();

    auto cmp = [&](const Point& lhs, const Point& rhs) { return std::tie(lhs.row, lhs.col) < std::tie(rhs.row, rhs.col); };

    for (const auto& pt : _pts)
    {
        minRow = std::min(pt.row, minRow);
        minCol = std::min(pt.col, minCol);
    }

    for (auto& pt : _pts)
    {
        pt.row -= minRow;
        pt.col -= minCol;
    }

    std::sort(_pts.begin(), _pts.end(), cmp);
}

void Shape::CalculateDimension()
{
    for (const auto& pt : _pts)
    {
        _height = std::max(pt.row + 1, _height);
        _width = std::max(pt.col + 1, _width);
    }
}

Shape Shape::Rotate() const
{
    Shape ret;
    ret._pts.reserve(_pts.size());

    size_t maxCol = 0;
    for (const auto& pt : _pts)
    {
        maxCol = std::max(pt.col, maxCol);
    }

    for (const auto& pt : _pts)
    {
        ret._pts.push_back({maxCol - pt.col, pt.row});
    }

    ret.Normalize();
    ret.CalculateDimension();

    return ret;
}

Shape Shape::Flip() const
{
    Shape ret;
    ret._pts.reserve(_pts.size());

    size_t maxCol = 0;
    for (const auto& pt : _pts)
    {
        maxCol = std::max(pt.col, maxCol);
    }

    for (const auto& pt : _pts)
    {
        ret._pts.push_back({ pt.row, maxCol - pt.col });
    }

    ret.Normalize();
    ret.CalculateDimension();

    return ret;
}

size_t Shape::GetHeight() const
{
    return _height;
}

size_t Shape::GetWidth() const
{
    return _width;
}

size_t Shape::GetArea() const
{
    return _pts.size();
}

std::vector<Shape> Shape::GenerateAllVariations() const
{
    std::vector<Shape> ret;

    Shape base = *this; // deep copies

    for (int f = 0; f < 2; f++)
    {
        Shape current = base;

        for (int r = 0; r < 4; r++)
        {
            bool duplicate = false;

            for (const auto& existing : ret)
            {
                if (existing == current)
                {
                    duplicate = true;
                    break;
                }
            }

            if (!duplicate)
                ret.push_back(current);

            current = current.Rotate();
        }

        base = base.Flip();
    }

    return ret;
}

ShapesAndRegions ParseShapesAndRegions(std::istream& input)
{
    ShapesAndRegions ret {};
    std::string line;
    while (std::getline(input, line))
    {
        if (line.empty())
        {
            continue;
        }

        // Check whether this is a pattern definition or a region
        if (line.back() == ':' && line.find('x') == std::string::npos)
        {
            size_t id = std::stoi(line);

            std::vector<std::pair<size_t, size_t>> pattern;

            for (int i = 0; i < 3; i++)
            {
                std::getline(input, line);
                for (size_t j = 0; j < line.length(); ++j)
                {
                    if (line[j] == '#')
                    {
                        pattern.push_back({i, j});
                    }
                }
            }

            ret.shapes.emplace(id, Shape(pattern));
        }
        else
        {
            std::stringstream ss(line);

            std::string dimensions;
            ss >> dimensions;

            size_t xPos = dimensions.find('x');

            size_t row = std::stoi(dimensions.substr(0, xPos));
            size_t col = std::stoi(dimensions.substr(xPos + 1));

            std::vector<uint16_t> values;
            uint16_t value;

            while (ss >> value)
            {
                values.push_back(value);
            }

            ret.regions.emplace_back(Region {.row = row, .col = col, .quantities = values});
        }
    }

    return ret;
}
