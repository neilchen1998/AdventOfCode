#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <iostream>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

/// @brief A transparent hash functor for std::string_view
struct StringHash
{
    // Enable heterogeneous lookup
    using is_transparent = void;

    [[nodiscard]] size_t operator()(std::string_view sv) const noexcept
    {
        return std::hash<std::string_view> {}(sv);
    }
};

// Use the transparent hash functor so that we can look up with std::string_view
// and avoid constructing a new string
using Racks = std::unordered_map<std::string, std::vector<std::string>, StringHash, std::equal_to<>>;

Racks ParseRacks(std::istream& input);
