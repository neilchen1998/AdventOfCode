#include "solution.hpp"

#include <algorithm>
#include <fmt/ranges.h>
#include <string>

#include "password_config.hpp"

std::string SolvePartOne(std::istream& input)
{
    const PasswordInfo info = ParseInput(input);

    std::string cur {info.seed};

    size_t i = 1;
    while (cur.length() < (info.start + info.length))
    {
        std::string next = cur.substr(i - 1, i);

        std::reverse(next.begin(), next.end());

        cur += next;

        ++i;
    }

    std::string ret = cur.substr(info.start - 1, info.length); // the input is 1-based

    return ret;
}
