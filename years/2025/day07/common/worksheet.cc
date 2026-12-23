#include "worksheet.hpp"

#include <cctype>
#include <cstddef>
#include <ranges>
#include <vector>

long long ApplyOp(long long lhs, long long rhs, char op)
{
    switch (op)
    {
    case '+':
        return lhs + rhs;
    case '-':
        return lhs - rhs;
    case '*':
        return lhs * rhs;
    default:
        return lhs;
    }
}

std::vector<long long> CalculateColumnWiseResult(const std::vector<std::vector<long long>>& inputs, const std::vector<char>& ops)
{
    std::vector<long long> colResult {inputs.front()};
    for (const std::vector<long long>& input : inputs | std::views::drop(1))
    {
        for (size_t i = 0; i < input.size(); ++i)
        {
            colResult[i] = ApplyOp(colResult[i], input[i], ops[i]);
        }
    }

    return colResult;
}
