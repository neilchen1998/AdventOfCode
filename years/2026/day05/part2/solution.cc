#include "solution.hpp"

#include <bitset>
#include <vector>

#include "digit_operations.hpp"

std::uint64_t SolvePartTwo(std::istream& input)
{
    const auto operations = GetOps(input);
    std::bitset<10000> visited;
    visited.set(0);
    std::vector<std::uint64_t> pending {0};
    std::uint64_t sum = 0;

    while (!pending.empty())
    {
        const auto current = pending.back();
        pending.pop_back();

        for (const auto& op : operations)
        {
            const auto next = op(current);
            if (next < visited.size() && !visited[next])
            {
                visited.set(next);
                pending.push_back(next);
                sum += next;
            }
        }
    }

    return sum;
}
