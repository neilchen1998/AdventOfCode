#include "square.hpp"

#include <cassert>
#include <cstddef>
#include <cstdint>
#include <fmt/core.h>
#include <fmt/ranges.h>
#include <string>
#include <vector>

#include "grid_geometry.hpp"

bool IsSquare(const std::vector<std::string>& map, const Position& topLeftPos, size_t len)
{
    const size_t x = topLeftPos.x;
    const size_t y = topLeftPos.y;

    // Validate top-left position
    if (x >= map.size() || y >= map[x].length())
    {
        return false;
    }

    // Validate bottom and right boundaries
    if (x + len >= map.size() || y + len >= map[x].length())
    {
        return false;
    }

    // Make sure all four corners contain '#'
    return (map[x][y] == '#') && (map[x + len][y] == '#') && (map[x + len][y + len] == '#') && (map[x][y + len] == '#');
}

size_t IsRotatedSquare(const std::vector<std::string>& map, std::unordered_set<Square, SquareHash>& cache, const Position& posA, const Position& posB)
{
    size_t ret = 0;
    int32_t deltaX = posA.x - posB.x;
    int32_t deltaY = posA.y - posB.y;

    auto is_within = [&](size_t x, size_t y) -> bool { return (x >= 0 && x < map.size() && y >= 0 && y < map[x].size()); };
    auto is_hashtag = [&](const Position& p) -> bool { return (map[p.x][p.y] == '#'); };

    // @brief Validates whether two candidate positions form an unvisited '#' pair.
    //
    // @param c First candidate position to check.
    // @param d Second candidate position to check.
    // @return TRUE if both positions are in-bounds '#' cells and unvisited in cache; FALSE otherwise.
    auto try_pair = [&](const Position& c, const Position& d) -> bool {
        return is_within(c.x, c.y) && is_within(d.x, d.y) && is_hashtag(c) && is_hashtag(d) && cache.find({posA, posB, c, d}) == cache.end();
    };

    // Check the first pair
    Position c = {posA.x - deltaY, posA.y + deltaX};
    Position d = {posB.x - deltaY, posB.y + deltaX};

    if (try_pair(c, d))
    {
        ++ret;
        cache.emplace(posA, posB, c, d);
    }

    // Check the second pair
    c = {posA.x + deltaY, posA.y - deltaX};
    d = {posB.x + deltaY, posB.y - deltaX};

    if (try_pair(c, d))
    {
        ++ret;
        cache.emplace(posA, posB, c, d);
    }

    return ret;
}
