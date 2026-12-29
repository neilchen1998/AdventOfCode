#include "solution.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <fmt/core.h>
#include <fmt/ranges.h>
#include <functional>
#include <iostream>
#include <istream>
#include <iterator>
#include <optional>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

#include "farm.hpp"

namespace
{

} // namespace

uint64_t SolvePartOne(std::istream& input)
{
    auto [shapes, regions] = ParseShapesAndRegions(input);

    return 0;
}
