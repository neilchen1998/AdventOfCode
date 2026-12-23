#include "solution.hpp"

#include <cstddef>
#include <fmt/core.h>
#include <iostream>
#include <sstream>
#include <string>

namespace
{
    bool IsInvalidOne(uint64_t number)
    {
        std::string str(std::to_string(number));
        std::size_t len = str.length();
        int half = len / 2;

        // If a number has an odd number of digit
        // This number does NOT contain repetitive pattern
        if (len % 2)
        {
            return false;
        }

        // Splice the number into two halves and compare them
        return (str.substr(half) == str.substr(0, half));
    }
}

uint64_t SolvePartOne(std::istream& input)
{
    std::string range;
    uint64_t ret = 0;

        while (std::getline(input, range, ','))
        {
            std::stringstream rangeStream(range);

            uint64_t first, second;
            char dash;

            if (rangeStream >> first >> dash >> second && dash == '-')
            {
                // fmt::println("First: {}, second: {}", first, second);

                for (uint64_t i = first; i <= second; ++i)
                {
                    ret += (IsInvalidOne(i)) ? i : 0;
                }
            }
            else
            {
                fmt::println(stderr, "Error: Invalid range '{}'", range);
                return 1;
            }
        }

    return ret;
}
