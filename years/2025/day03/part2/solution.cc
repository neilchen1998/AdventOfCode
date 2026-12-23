#include "solution.hpp"

#include <cstddef>
#include <fmt/core.h>
#include <iostream>
#include <string>

namespace
{
    uint64_t CalculateJoltageTwo(std::string_view batteries)
    {
        int targetSz = 12;
        int removalCnt = batteries.size() - targetSz;
        std::string selected;
        selected.reserve(targetSz);

        for (char battery : batteries)
        {
            while (removalCnt > 0 && !selected.empty() && battery > selected.back())
            {
                selected.pop_back();
                --removalCnt;
            }

            selected.push_back(battery);
        }

        selected.resize(targetSz);

        uint64_t ret = 0;
        for (const char digit : selected)
        {
            ret = ret * 10 + (digit - '0');
        }

        return ret;
    }
}

uint64_t SolvePartTwo(std::istream& input)
{
    std::string line;
    uint64_t ret = 0;
    while (std::getline(input, line))
    {
        // fmt::println("Batteries: {}", line);
        ret += CalculateJoltageTwo(line);
    }

    return ret;
}
