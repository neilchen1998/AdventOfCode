#include "solution.hpp"

#include <cstddef>
#include <fmt/core.h>
#include <iostream>

#include "diagram.hpp"
#include "grid_geometry.hpp"    // directions8

namespace
{
std::vector<std::pair<int, int>> FindAccessible(const std::vector<std::vector<char>>& map)
{
    const size_t M = map.size();
    const size_t N = map.front().size();
    std::vector<std::pair<int, int>> ret;

    for (size_t i = 0; i < M; ++i)
    {
        for (size_t j = 0; j < N; ++j)
        {
            if (map[i][j] != '@')
            {
                continue;
            }

            int adjCnt = 0;
            for (int dir = 0; dir < 8; ++dir)
            {
                size_t u = i + directions8[dir].first, v = j + directions8[dir].second;
                if (u >= 0 && u < M && v >= 0 && v < N && map[u][v] == '@')
                {
                    ++adjCnt;
                }
            }

            if (adjCnt < 4)
            {
                ret.emplace_back(i, j);
            }
        }
    }

    return ret;
}

long long FindNumberOfRemovals(std::vector<std::vector<char>> map)
{
    long long ret = 0;

    while (true)
    {
        auto removals = FindAccessible(map);

        if (removals.empty())
        {
            return ret;
        }

        ret += removals.size();

        for (const auto& [x, y] : removals)
        {
            map[x][y] = 'x';
        }
    }

    return ret;
}
} // namespace

uint64_t SolvePartTwo(std::istream& input)
{
    Diagram map = LoadDiagram(input);
    return FindNumberOfRemovals(map);
}
