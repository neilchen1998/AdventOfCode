#pragma once

#include <cstddef>
#include <cstdint>
#include <iostream>
#include <ranges>
#include <unordered_map>
#include <vector>

#include "grid_geometry.hpp"

class Shape
{
  public:
    Shape() = default;

    Shape(const std::vector<std::pair<size_t, size_t>>& pts);

    bool operator==(const Shape& other) const noexcept = default;

    Shape Rotate() const;

    Shape Flip() const;

    size_t GetHeight() const;

    size_t GetWidth() const;

    size_t GetArea() const;

    std::vector<Shape> GenerateAllVariations() const;

  private:
    void Normalize();

    void CalculateDimension();

  private:
    std::vector<Point> _pts;

    size_t _height = 0;

    size_t _width = 0;
};

struct Region
{
    size_t row;
    size_t col;
    std::vector<uint16_t> quantities;
};

struct ShapesAndRegions
{
    std::unordered_map<uint8_t, Shape> shapes;
    std::vector<Region> regions;
};

ShapesAndRegions ParseShapesAndRegions(std::istream& input);
