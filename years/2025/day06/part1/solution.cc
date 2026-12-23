#include "solution.hpp"

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <iostream>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

#include "worksheet.hpp"

namespace
{

} // namespace

uint64_t SolvePartOne(std::istream& input)
{
    std::string line;
    std::vector<std::vector<long long>> inputs;
    std::vector<char> ops;
    bool opPart = false;
    while (std::getline(input, line))
    {
        std::istringstream iss(line);

        if (!opPart)
        {
            std::vector<long long> numbers;
            long long num;

            if (iss >> num)
            {
                numbers.push_back(num);

                while (iss >> num)
                {
                    numbers.push_back(num);
                }

                inputs.push_back(numbers);
            }
            else
            {
                opPart = true;
            }
        }

        if (opPart)
        {
            std::istringstream iss(line); // re-captures the line again
            char op;

            while (iss >> op)
            {
                ops.push_back(op);
            }
        }
    }

    std::vector<long long> colResult = CalculateColumnWiseResult(inputs, ops);

    return std::accumulate(colResult.begin(), colResult.end(), 0L);
}
