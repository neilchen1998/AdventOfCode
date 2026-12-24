#include "solution.hpp"

#include <cstddef>
#include <fmt/core.h>
#include <iostream>

#include "ingredient.hpp"

uint64_t SolvePartTwo(std::istream& input)
{
    uint64_t ret = 0;
    const auto& [organizedRanges, _] = ReadIngredients(input);

    for (const auto& [start, end] : organizedRanges)
    {
        ret += (end - start + 1);
    }

    return ret;
}
