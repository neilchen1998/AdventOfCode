#include "solution.hpp"

#include <algorithm>
#include <string>

#include "string_period.hpp"

uint64_t SolvePartTwo(std::istream& input)
{
    std::string target;

    std::string line;
    while (std::getline(input, line))
    {
        line.erase(std::remove(line.begin(), line.end(), '\0'), line.end()); // removes the null terminator at the end

        target += line;
    }

    return FindShortestPeriod(target);
}
