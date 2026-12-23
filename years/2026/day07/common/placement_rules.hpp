#pragma once

#include <cstddef>
#include <cstdint>
#include <fmt/ranges.h>
#include <istream>
#include <string>
#include <variant>
#include <vector>

struct Point
{
    int32_t x {};
    int32_t y {};

    [[nodiscard]]
    Point operator+(const Point& other) const noexcept
    {
        return {x + other.x, y + other.y};
    }

    [[nodiscard]]
    Point operator-(const Point& other) const noexcept
    {
        return {x - other.x, y - other.y};
    }

    bool operator==(const Point&) const = default;
};

template <>
struct fmt::formatter<Point> : fmt::formatter<std::string>
{
    auto format(const Point& p, fmt::format_context& ctx) const
    {
        return fmt::format_to(ctx.out(), "({}, {})", p.x, p.y);
    }
};

struct AbsolutePointRule
{
    std::string node;
    int32_t x;
    int32_t y;
};

struct RelativePointRule
{
    std::string node;
    std::string ref;
    int32_t dx;
    int32_t dy;
};

struct MidPointRule
{
    std::string node;
    std::string ref1;
    std::string ref2;
};

using PlacementRule = std::variant<AbsolutePointRule, RelativePointRule, MidPointRule>;
std::vector<PlacementRule> ParseRules(std::istream& input);
