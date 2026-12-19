#include "solution.hpp"

#include <algorithm>
#include <cstdint>
#include <unordered_map>
#include <utility>
#include <vector>
#include <ranges>

uint64_t SolvePartTwo(std::istream& input)
{
    std::uint64_t ret = 1;
    std::unordered_map<uint64_t, uint16_t> cnts;

    std::uint64_t num;
    while (input >> num)
    {
        ++cnts[num];
    }

    // fmt::println("Cnts: {}", cnts);

    std::vector<std::pair<uint64_t, uint16_t>> entries(cnts.begin(), cnts.end());

    std::partial_sort(entries.begin(), entries.begin() + 3, entries.end(), [](const auto& a, const auto& b) {
        if (a.second != b.second)
        {
            return a.second < b.second;
        }
        return a.first > b.first;
    });

    // Only take the first three entries
    for (const auto& entry : entries | std::views::take(3))
    {
        ret *= entry.first;
    }

    return ret;
}
