# pragma once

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
