#pragma once

#include <algorithm>
#include <array>
#include <cassert>
#include <compare>
#include <concepts>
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
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

template <typename T>
concept Numeric = std::integral<T> || std::floating_point<T>;

template <typename T>
concept Scalar = std::is_arithmetic_v<std::remove_cvref_t<T>> && !std::is_same_v<std::remove_cvref_t<T>, bool>;

template <typename T>
using ExpressionStorage = std::conditional_t<std::is_lvalue_reference_v<T>, T, std::remove_cvref_t<T>>;

template <typename E>
concept PositionExpression = requires(const E& expr) {
    { expr.x() } noexcept -> Numeric;
    { expr.y() } noexcept -> Numeric;

    // Make sure both expr.x() and expr.y() share the same common type
    requires std::common_with<decltype(expr.x()), decltype(expr.y())>;
};

struct Position
{
    size_t x;
    size_t y;

    auto operator<=>(const Position&) const = default;
};

template <PositionExpression L, PositionExpression R, typename Op>
class PositionBinaryExpression
{
  public:
    constexpr PositionBinaryExpression(L&& lhs, R&& rhs) : _lhs(std::forward<L>(lhs)), _rhs(std::forward<R>(rhs))
    {
    }

    constexpr auto x() const
    {
        return op(_lhs.x(), _rhs.x());
    }
    constexpr auto y() const
    {
        return op(_lhs.y(), _rhs.y());
    }

  private:
    ExpressionStorage<L> _lhs;
    ExpressionStorage<R> _rhs;
};

template <PositionExpression E, Scalar S, typename Op>
struct PositionScalarExpression
{
    [[no_unique_address]] Op op {};
    E expr;
    S scalar;

    constexpr PositionScalarExpression(E e, S s) : expr(std::move(e)), scalar(std::move(s))
    {
    }

    constexpr auto x() const
    {
        return op(scalar, expr.x());
    }

    constexpr auto y() const
    {
        return op(scalar, expr.y());
    }
};

template <PositionExpression E, typename Op>
struct PositionUnaryExpression
{
    [[no_unique_address]] Op op {};
    E expr;

    constexpr explicit PositionUnaryExpression(E&& e) : expr(std::forward<E>(e))
    {
    }

    constexpr auto x() const
    {
        return op(expr.x());
    }
    constexpr auto y() const
    {
        return op(expr.y());
    }
};

template <PositionExpression L, PositionExpression R>
constexpr auto operator+(L&& lhs, R&& rhs)
{
    return PositionBinaryExpression<L, R, std::plus<>> {std::forward<L>(lhs), std::forward<R>(rhs)};
}

template <PositionExpression L, PositionExpression R>
constexpr auto operator-(L&& lhs, R&& rhs)
{
    return PositionBinaryExpression<L, R, std::minus<>> {std::forward<L>(lhs), std::forward<R>(rhs)};
}

template <PositionExpression E>
constexpr auto operator-(E&& expr)
{
    return PositionUnaryExpression<E, std::negate<>> {std::forward<E>(expr)};
}

template <Scalar S, PositionExpression E>
constexpr auto operator*(S&& scalar, E&& expr)
{
    return PositionScalarExpression<E, std::decay_t<S>, std::multiplies<>> {std::forward<E>(expr), std::forward<S>(scalar)};
}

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
