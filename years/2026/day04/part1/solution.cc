#include "solution.hpp"

#include <fmt/ranges.h>
#include <string>
#include <vector>

#include "string_period.hpp"

uint64_t SolvePartOne(std::istream& input)
{
    uint64_t ret = 0;
    std::vector<std::string> targets;

    std::string line;
    while (std::getline(input, line))
    {
        targets.push_back(line);
    }

    for (const std::string& target : targets)
    {
        ret += FindShortestPeriod(target);
    }

    return ret;
}
