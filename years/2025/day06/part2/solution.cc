#include "solution.hpp"

#include <algorithm>
#include <cctype>
#include <cstddef>
#include <iostream>
#include <numeric>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

#include "worksheet.hpp"

uint64_t SolvePartTwo(std::istream& input)
{
    std::string line;
    std::vector<std::string> rawInputs;
    std::vector<uint64_t> colResult;
    while (std::getline(input, line))
    {
        if (line.empty())
        {
            continue;
        }

        rawInputs.push_back(line);
    }

    // Find the max. width from all input lines
    size_t width = 0;
    for (const std::string_view row : rawInputs)
    {
        width = std::max(row.length(), width);
    }

    std::vector<std::string> section;
    for (size_t i = width; i-- > 0;)
    {
        std::string col;
        for (const auto& row : rawInputs)
        {
            col += (i < row.size() ? row[i] : ' ');
        }

        // Continue if this column does not contain any digits
        if (col.find_first_not_of(" \t\n\r\f\v") == std::string::npos)
        {
            continue;
        }

        section.push_back(col);

        if (col.back() == '+' || col.back() == '*')
        {
            uint64_t sectionAns = ParseColumn<uint64_t>(col.substr(0, col.length() - 1));
            char op = col.back();
            for (const std::string& num : section | std::views::take(section.size() - 1)) // gets rid of the last element
            {
                uint64_t val = ParseColumn<uint64_t>(num);
                sectionAns = ApplyOp(sectionAns, val, op);
            }

            colResult.push_back(sectionAns);

            section.clear();
        }
    }

    return std::accumulate(colResult.begin(), colResult.end(), 0ULL);
}
