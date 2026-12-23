#include "solution.hpp"

#include <fmt/ranges.h>
#include <numeric>
#include <unordered_set>
#include <vector>

#include "digit_operations.hpp"

void DFSOne(const std::vector<Operation>& operations, uint64_t curNum, std::unordered_set<uint64_t>& results, std::size_t cnt = 0)
{
    if (cnt == 3)
    {
        return;
    }

    for (const auto& op : operations)
    {
        std::uint64_t nextNum = op(curNum);

        results.insert(nextNum);

        DFSOne(operations, nextNum, results, cnt + 1);
    }
}
std::uint64_t SolvePartOne(std::istream& input)
{
    std::unordered_set<uint64_t> uniqueResults;

    std::vector<Operation> operations = GetOps(input);

    uint64_t curNum = 0;

    DFSOne(operations, curNum, uniqueResults);

    return std::accumulate(uniqueResults.begin(), uniqueResults.end(), std::uint64_t {0});
}
