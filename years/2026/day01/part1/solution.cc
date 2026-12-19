#include "solution.hpp"

#include <algorithm>
#include <cstdint>
#include <ranges>
#include <unordered_map>
#include <utility>
#include <vector>

uint64_t SolvePartOne(std::istream& input)
{
    uint64_t ret = 1;
    std::unordered_map<uint64_t, std::uint16_t> cnts;

    uint64_t num;
    while (input >> num)
    {
        ++cnts[num];
    }

    std::vector<std::pair<uint64_t, std::uint16_t>> entries(
        cnts.begin(), cnts.end()
    );

    const auto count = std::min<std::size_t>(3, entries.size());

    std::partial_sort(
        entries.begin(),
        entries.begin() + count,
        entries.end(),
        [](const auto& a, const auto& b) {
            if (a.second != b.second)
                return a.second > b.second;

            return a.first < b.first;
        }
    );

    for (const auto& entry : entries | std::views::take(3))
    {
        ret *= entry.first;
    }

    return ret;
}
