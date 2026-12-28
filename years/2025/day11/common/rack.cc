#include "rack.hpp"

#include <algorithm>
#include <cstdarg>
#include <cstddef>
#include <cstdint>
#include <fmt/core.h>
#include <fmt/ranges.h>
#include <iostream>
#include <istream>
#include <optional>
#include <sstream>
#include <stdexcept>
#include <vector>

Racks ParseRacks(std::istream& input)
{
    Racks racks;
    std::string line;

    while (std::getline(input, line))
    {
        std::stringstream ss(line);

        std::string key;
        getline(ss, key, ':');

        std::string value;
        while (ss >> value)
        {
            racks[key].push_back(value);
        }
    }

    return racks;
}
