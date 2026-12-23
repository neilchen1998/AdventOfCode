#include "solution.hpp"

#include <cctype>
#include <cstddef>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>
#include <ranges>

#include "worksheet.hpp"

namespace
{

} // namespace

uint64_t SolvePartTwo(std::istream& input)
{
    // Part Two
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

    std::vector<std::string> section;
    for (int i = rawInputs.front().size() - 1; i >= 0; --i)
    {
        std::string col;
        for (const auto& row : rawInputs)
        {
            col += row[i];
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

    return std::accumulate(colResult.begin(), colResult.end(), 0LL);
}
