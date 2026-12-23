#pragma once

#include <cstddef>
#include <cstdint>
#include <fmt/ranges.h>
#include <istream>
#include <string>
#include <string_view>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct Point
{
    size_t x {};
    size_t y {};

    uint64_t operator-(const Point& other) const noexcept
    {
        const uint64_t dx = (x >= other.x) ? (x - other.x) : (other.x - x);
        const uint64_t dy = (y >= other.y) ? (y - other.y) : (other.y - y);
        return dx + dy;
    }

    bool operator==(const Point&) const = default;
};

template <>
struct fmt::formatter<Point> : fmt::formatter<std::string_view>
{
    auto format(const Point& p, fmt::format_context& ctx) const
    {
        return fmt::format_to(ctx.out(), "({}, {})", p.x, p.y);
    }
};
std::unordered_map<size_t, std::vector<size_t>> GenerateMap(std::istream& input);
std::unordered_map<size_t, std::unordered_set<size_t>> GenerateAdjacenyGraph(const std::unordered_map<size_t, std::vector<size_t>>& map);
