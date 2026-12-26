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

#include "rack.hpp"

uint64_t SolvePartOne(std::istream& input)
{
    Racks racks = ParseRacks(input);

    // Use the transparent hash functor so that we can look up with std::string_view
    // and avoid constructing a new string
    std::unordered_map<std::string, uint64_t, StringHash, std::equal_to<>> memo;

    auto dfs = [&](auto&& self, std::string_view node) -> uint64_t {
        if (node == "out")
        {
            return 1;
        }

        if (auto it = memo.find(node); it != memo.end())
        {
            return it->second;
        }

        uint64_t paths = 0;

        if (auto it = racks.find(node); it != racks.end())
        {
            for (const std::string& neighbour : it->second)
            {
                paths += self(self, neighbour);
            }
        }

        memo.emplace(node, paths);

        return paths;
    };

    return dfs(dfs, "you");
}
