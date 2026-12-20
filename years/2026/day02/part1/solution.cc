#include "solution.hpp"

#include <algorithm>
#include <cstdint>
#include <ranges>
#include <unordered_map>
#include <utility>
#include <vector>

#include "colour_wheel.hpp"

std::uint64_t SolvePartOne(std::istream& input)
{
    std::uint64_t ret = 0;

    std::string instructions;
    std::getline(input, instructions);

    // fmt::println("First 10 instructions: {:.10}", instructions);

    size_t cur = 0;
    size_t next;

    for (const char instruction : instructions)
    {
        size_t step;
        switch (instruction)
        {
        case 'r':
            step = redStep;
            break;
        case 'o':
            step = orangeStep;
            break;
        case 'y':
            step = yellowStep;
            break;
        case 'g':
            step = greenStep;
            break;
        case 'b':
            step = blueStep;
            break;
        case 'v':
            step = violetStep;
            break;
        default:
            continue;
        }

        next = FindNextPosition(cur, step);

        // fmt::println("Instruction: {}, cur: {}, step: {}, next: {}", instruction, cur, step, next);

        ret += (next - cur);

        cur = next;
    }

    return ret;
}
