#include "solution.hpp"

#include <cstdint>
#include <istream>

uint64_t SolvePartOne(std::istream& input)
{
    int pos = 50;
    int zeroCnt = 0;

    char dir;
    int dist;

    while (input >> dir >> dist)
    {
        pos += (dir == 'R') ? dist : -dist;
        pos = (pos % 100 + 100) % 100;

        zeroCnt += (pos == 0);
    }

    return zeroCnt;
}
