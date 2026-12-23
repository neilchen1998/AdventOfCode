#include "solution.hpp"

#include <cstddef>
#include <fmt/core.h>
#include <iostream>
#include <sstream>
#include <string>

namespace
{
    bool IsInvalidTwo(long long number)
    {
        // The oldest trick in the book
        // If you want to check if a pattern exists, then create a new string that is consist of the original string twice
        // then search for the original string in it
        // Let say an invalid string is ABCABC, then the new string will be ABCABCABCABC
        // You can find that "ABCABC" appears in "BCABCABCAB"
        std::string str(std::to_string(number));
        std::string doubled = str + str;
        std::string_view inner(doubled.data() + 1, doubled.size() - 2);

        return (inner.find(str) != std::string_view::npos);
    }
}

uint64_t SolvePartTwo(std::istream& input)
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
                    ret += (IsInvalidTwo(i)) ? i : 0;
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
