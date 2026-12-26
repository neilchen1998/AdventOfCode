#include "solution.hpp"

#include <algorithm>
#include <bitset>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <iostream>
#include <string>
#include <string_view>
#include <vector>

#include "rack.hpp"

namespace
{
struct State
{
    std::string node;
    std::bitset<2> visited;

    bool operator==(const State& other) const = default;
};

struct StateView
{
    std::string_view node;
    std::bitset<2> visited;

    bool operator==(const StateView& other) const = default;
};

struct StateHash
{
    using is_transparent = void;

    size_t operator()(const State& s) const noexcept
    {
        return custom_hash(s.node, s.visited);
    }

    size_t operator()(const StateView& s) const noexcept
    {
        return custom_hash(s.node, s.visited);
    }

  private:
    static size_t custom_hash(std::string_view node, std::bitset<2> visisted) noexcept
    {
        size_t h1 = std::hash<std::string_view> {}(node);
        size_t h2 = std::hash<unsigned long> {}(visisted.to_ulong());

        h1 ^= h2 + 0x9e3779b9 + (h1 << 6) + (h1 >> 2);
        return h1;
    }
};

struct StateEqual
{
    using is_transparent = void;

    bool operator()(const State& lhs, const State& rhs) const noexcept
    {
        return (lhs.node == rhs.node) && (lhs.visited == rhs.visited);
    }

    bool operator()(const State& s, const StateView& sv) const noexcept
    {
        return (s.node == sv.node) && (s.visited == sv.visited);
    }

    bool operator()(const StateView& sv, const State& s) const noexcept
    {
        return (*this)(s, sv);
    }
};
} // namespace

uint64_t SolvePartTwo(std::istream& input)
{
    Racks racks = ParseRacks(input);

    // Use the transparent hash functor so that we can look up with std::string_view
    // and avoid constructing a new string
    std::unordered_map<State, uint64_t, StateHash, StateEqual> memo;

    auto dfs = [&](auto&& self, std::string_view node, std::bitset<2> visited) -> uint64_t {
        if (node == "dac")
        {
            visited.set(0);
        }

        if (node == "fft")
        {
            visited.set(1);
        }

        if (node == "out")
        {
            // Only return 1 if both 'dac' and 'fft' have been visited
            return (visited.all()) ? 1 : 0;
        }

        StateView state {node, visited};

        if (auto it = memo.find(state); it != memo.end())
        {
            return it->second;
        }

        uint64_t paths = 0;

        if (auto it = racks.find(state.node); it != racks.end())
        {
            for (const std::string& neighbour : it->second)
            {
                paths += self(self, neighbour, visited);
            }
        }

        memo.emplace(State {std::string(node), visited}, paths);

        return paths;
    };

    return dfs(dfs, "svr", std::bitset<2> {});
}
