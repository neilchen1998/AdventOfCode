#include "solution.hpp"

#include <algorithm>
#include <cstdint>
#include <ranges>
#include <unordered_map>
#include <utility>
#include <vector>

#include "colour_wheel.hpp"

std::uint64_t SolvePartTwo(std::istream& input)
{
    std::string instructions;
    std::getline(input, instructions);

    std::array<uint16_t, 6> cnts {};
    for (const char instruction : instructions)
    {
        switch (instruction)
        {
        case 'r':
            ++cnts[0];
            break;
        case 'o':
            ++cnts[1];
            break;
        case 'y':
            ++cnts[2];
            break;
        case 'g':
            ++cnts[3];
            break;
        case 'b':
            ++cnts[4];
            break;
        case 'v':
            ++cnts[5];
            break;
        default:
            continue;
        }
    }

    // fmt::println("First 10 instructions: {:.10}", instructions);

    size_t cur = 0;
    size_t numOfInstructions = instructions.length();

    while (numOfInstructions > 0)
    {
        // Figure out all the six options that we have
        std::array<uint16_t, 6> candidates {};
        candidates[0] = (cnts[0] > 0) ? FindNextPosition(cur, redStep) : 0;
        candidates[1] = (cnts[1] > 0) ? FindNextPosition(cur, orangeStep) : 0;
        candidates[2] = (cnts[2] > 0) ? FindNextPosition(cur, yellowStep) : 0;
        candidates[3] = (cnts[3] > 0) ? FindNextPosition(cur, greenStep) : 0;
        candidates[4] = (cnts[4] > 0) ? FindNextPosition(cur, blueStep) : 0;
        candidates[5] = (cnts[5] > 0) ? FindNextPosition(cur, violetStep) : 0;

        // Find the option that can take us the furthest and its index
        auto it = std::max_element(candidates.begin(), candidates.end());
        size_t maxIdx = static_cast<size_t>(it - candidates.begin());

        // Move to the next step
        cur = candidates[maxIdx];
        --cnts[maxIdx];
        --numOfInstructions;

        // Being greedy and just exhaust all the instructions since we can jump 6 steps by choosing the same colour
        if (cnts[maxIdx] > 0)
        {
            cur += (numOfColours * cnts[maxIdx]);
            numOfInstructions -= cnts[maxIdx];
            cnts[maxIdx] = 0; // resets the instructions
        }
    }

    return static_cast<uint64_t>(cur);
}
