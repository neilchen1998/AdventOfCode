#pragma once

#include <charconv>
#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

template <typename T>
T ParseColumn(std::string_view col)
{
    std::string digits;

    for (char c : col)
    {
        if (std::isdigit(c))
        {
            digits += c;
        }
    }

    T ret {};

    std::from_chars(digits.data(), digits.data() + digits.size(), ret);

    return ret;
}

long long ApplyOp(long long lhs, long long rhs, char op);

std::vector<long long> CalculateColumnWiseResult(const std::vector<std::vector<long long>>& inputs, const std::vector<char>& ops);
