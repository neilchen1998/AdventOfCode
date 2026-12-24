#pragma once

#include <algorithm>
#include <array>
#include <cassert>
#include <compare>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <fmt/core.h>
#include <fmt/ranges.h>
#include <fstream>
#include <functional>
#include <iostream>
#include <optional>
#include <ranges>
#include <sstream>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

struct Position
{
    size_t x;
    size_t y;

    auto operator<=>(const Position&) const = default;
};

template <>
struct fmt::formatter<Position> : fmt::formatter<std::string_view>
{
    auto format(const Position& p, fmt::format_context& ctx) const
    {
        return fmt::format_to(ctx.out(), "({}, {})", p.x, p.y);
    }
};

struct Position3D
{
    size_t x;
    size_t y;
    size_t z;

    Position3D(size_t x, size_t y, size_t z) : x(x), y(y), z(z)
    {
    }

    auto operator<=>(const Position3D&) const = default;

    size_t DistanceSquare(const Position3D& other) const
    {
        const auto dx = x > other.x ? x - other.x : other.x - x;
        const auto dy = y > other.y ? y - other.y : other.y - y;
        const auto dz = z > other.z ? z - other.z : other.z - z;

        return dx * dx + dy * dy + dz * dz;
    }
};

struct Point
{
    size_t row;
    size_t col;

    template <std::integral T, std::integral U>
    constexpr Point(T r, U c) : row(ToSizeT(r)), col(ToSizeT(c))
    {
    }

    auto operator==(const Point& other) const -> bool = default;

    [[nodiscard]] constexpr size_t GetManhattanDist(const Point& other) const noexcept
    {
        const size_t dr = (row > other.row) ? (row - other.row) : (other.row - row);
        const size_t dc = (col > other.col) ? (col - other.col) : (other.col - col);
        return dr + dc;
    }

  private:
    template <std::integral V>
    static constexpr size_t ToSizeT(V val)
    {
        if (!std::in_range<size_t>(val))
        {
            throw std::out_of_range("Point coordinate out of range for size_t");
        }

        return static_cast<size_t>(val);
    }
};

template <>
struct fmt::formatter<Point> : fmt::formatter<std::string_view>
{
    auto format(const Point& p, fmt::format_context& ctx) const
    {
        return fmt::format_to(ctx.out(), "({}, {})", p.row, p.col);
    }
};

struct PointHash
{
    size_t operator()(const Point& p) const
    {
        size_t seed = 0;

        seed ^= std::hash<size_t> {}(p.col) + 0x9e3779b9 + (seed << 6) + (seed >> 2);

        seed ^= std::hash<size_t> {}(p.row) + 0x9e3779b9 + (seed << 6) + (seed >> 2);

        return seed;
    }
};

struct Square
{
    Position p1;
    Position p2;
    Position p3;
    Position p4;

    auto sorted() const
    {
        std::array pts {p1, p2, p3, p4};
        std::ranges::sort(pts);
        return pts;
    }

    bool operator==(const Square& other) const
    {
        return sorted() == other.sorted();
    }
};

struct PositionHash
{
    size_t operator()(const Position& p) const
    {
        size_t seed = 0;

        seed ^= std::hash<size_t> {}(p.x) + 0x9e3779b9 + (seed << 6) + (seed >> 2);

        seed ^= std::hash<size_t> {}(p.y) + 0x9e3779b9 + (seed << 6) + (seed >> 2);

        return seed;
    }
};

struct SquareHash
{
    size_t operator()(const Square& square) const
    {
        size_t seed = 0;

        for (const auto& p : square.sorted())
        {
            seed ^= std::hash<size_t> {}(p.x) + 0x9e3779b9 + (seed << 6) + (seed >> 2);

            seed ^= std::hash<size_t> {}(p.y) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
        }

        return seed;
    }
};

using GridMap = std::vector<std::string>;

enum class Direction
{
    Up,
    Left,
    Down,
    Right,
};

constexpr std::array<std::pair<int, int>, 4> dirOffsets = {{
    {-1, 0}, // Up
    {0, -1}, // Left
    {1, 0},  // Down
    {0, 1},  // Right
}};

constexpr std::array<std::pair<int, int>, 8> directions8 = {{
    {1, 0},   // Down
    {1, -1},  // Down-left
    {0, -1},  // Left
    {-1, -1}, // Up-left
    {-1, 0},  // Up
    {-1, 1},  // Up-right
    {0, 1},   // Right
    {1, 1},   // Down-right
}};
