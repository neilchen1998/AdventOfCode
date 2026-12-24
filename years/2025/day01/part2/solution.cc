#include "solution.hpp"

#include <cstdint>
#include <istream>

uint64_t SolvePartTwo(std::istream& input)
{
    int pos = 50;
    uint64_t zeroTouchCnt = 0;

    char dir;
    int dist;

    while (input >> dir >> dist)
    {
        if (dir == 'R')
        {
            zeroTouchCnt += (pos + dist) / 100;
            pos = (pos + dist) % 100;
        }
        else if (dir == 'L')
        {
            if (pos == 0)
            {
                // When the position is at 0, it takes 100 ticks to reach position 0 again
                zeroTouchCnt += dist / 100;
            }
            else if (dist >= pos)
            {
                // We will be reaching position 0 at least once
                // and we need to calculate the remaining left rotation left
                zeroTouchCnt += 1;
                zeroTouchCnt += (dist - pos) / 100;
            }
            // else if (dist < pos)
            {
                // This is a trivial case since the dial will not cross position 0
                // due to insufficient amount of left rotations
            }

            pos = (pos - (dist % 100) + 100) % 100;
        }
    }
    return zeroTouchCnt;
}
