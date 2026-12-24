#include "solution.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iostream>
#include <vector>

#include "manual.hpp"
#include "ortools/sat/cp_model.h"

namespace
{
    std::optional<int64_t> SolveMinimumJoltage(const Manual& manual)
    {

    }
} // namespace

std::uint64_t SolvePartTwo(std::istream& input)
{
    uint64_t ret = 0;

    std::vector<Manual> manuals = ParseManual(input);

    for (const Manual& manual : manuals)
    {
        auto result = SolveMinimumJoltage(manual);

        if (!result)
        {
            throw std::runtime_error("Error");
        }

        // fmt::println("Cost: {}", *result);

        ret += *result;
    }

    return ret;
}
