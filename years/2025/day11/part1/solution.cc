#include "solution.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <fmt/core.h>
#include <fmt/ranges.h>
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

    std::unordered_map<std::string, uint64_t> memo;

    auto dfs = [&](auto&& self, std::string_view node) -> uint64_t {
        if (node == "out")
        {
            return 1;
        }

        if (auto it = memo.find(std::string(node)); it != memo.end())
        {
            return it->second;
        }

        uint64_t paths = 0;

        for (const std::string& neighbour : racks.at(std::string(node)))
        {
            paths += self(self, neighbour);
        }

        memo[std::string(node)] = paths;

        return paths;
    };

    return dfs(dfs, "you");
}
