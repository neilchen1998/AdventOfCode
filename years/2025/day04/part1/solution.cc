#include "solution.hpp"

#include <cstddef>
#include <fmt/core.h>
#include <iostream>
#include <string>

#include "diagram.hpp"
#include "grid_geometry.hpp"    // directions8

namespace
{
uint64_t FindNumberOfAccesses(const std::vector<std::vector<char>>& map)
{
    const size_t M = map.size();
    const size_t N = map.front().size();
    uint64_t ret = 0;

    for (size_t i = 0; i < M; ++i)
    {
        for (size_t j = 0; j < N; ++j)
        {
            if (map[i][j] != '@')
            {
                continue;
            }

            int adjCnt = 0;
            for (size_t dir = 0; dir < 8; ++dir)
            {
                size_t u = i + directions8[dir].first, v = j + directions8[dir].second;
                if (u >= 0 && u < M && v >= 0 && v < N && map[u][v] == '@')
                {
                    ++adjCnt;
                }
            }

            ret += (adjCnt < 4);
        }
    }

    return ret;
}
} // namespace

uint64_t SolvePartOne(std::istream& input)
{
    Diagram map = LoadDiagram(input);
    return FindNumberOfAccesses(map);
}
