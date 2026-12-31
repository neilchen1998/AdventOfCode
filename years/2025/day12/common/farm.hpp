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

    /// @brief Rotates the shape CCW by 90 degrees.
    /// @return A new Shape instance rotated 90 degrees CCW.
    Shape Rotate() const;

    /// @brief Flips the shape horizontally w.r.t the vertical axis.
    /// @return A new Shape instance mirrored across the vertical axis.
    Shape Flip() const;

    size_t GetHeight() const;

    size_t GetWidth() const;

    size_t GetArea() const;

    std::vector<Shape> GenerateAllVariations() const;

    /// @brief Gets the points of the shape.
    /// @return The points.
    inline const std::vector<Point>& GetPoints() const noexcept
    {
        return _pts;
    }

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
    std::vector<uint16_t> cnts;
};

struct ShapesAndRegions
{
    std::unordered_map<uint8_t, Shape> shapes;
    std::vector<Region> regions;
};

ShapesAndRegions ParseShapesAndRegions(std::istream& input);
