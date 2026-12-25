#include "manual.hpp"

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

#include "ortools/sat/cp_model.h"

std::vector<int16_t> ParseLight(std::string_view lights)
{
    const size_t N = lights.length();
    std::vector<int16_t> ret(N, 0);

    for (size_t i = 0; i < N; ++i)
    {
        if (lights[i] == '#')
        {
            ret[i] = 1;
        }
    }

    return ret;
}

std::vector<Manual> ParseManual(std::istream& input)
{
    std::vector<Manual> ret;
    std::string line;

    while (std::getline(input, line))
    {
        // E.g., [.##.] (3) (1,3) (2) (2,3) (0,2) (0,1) {3,5,4,7}
        Manual manual;

        // Parse lights ([.##.])
        std::size_t pos = line.find('[');
        std::size_t end = line.find(']');

        const std::string_view rawLights = std::string_view {line}.substr(pos + 1, end - pos - 1);
        manual.lights = ParseLight(rawLights);

        // Parse groups ('(3) (1,3) (2) (2,3) (0,2) (0,1)')
        pos = end + 1;
        end = line.find('{');

        // Get each group
        while ((pos = line.find('(', pos)) != std::string::npos && pos < end)
        {
            std::size_t close = line.find(')', pos);

            std::string contents = line.substr(pos + 1, close - pos - 1);

            // Get each number within the same group
            std::vector<int16_t> group;
            std::stringstream ss(contents);
            std::string num;
            while (std::getline(ss, num, ','))
            {
                group.push_back(std::stoi(num));
            }

            manual.groups.push_back(group);
            pos = close + 1;
        }

        // Parse values ({3,5,4,7})
        pos = line.find('{');
        end = line.find('}', pos);

        std::string contents = line.substr(pos + 1, end - pos - 1);

        std::stringstream ss(contents);
        std::string num;
        while (std::getline(ss, num, ','))
        {
            manual.values.push_back(std::stoi(num));
        }

        ret.push_back(std::move(manual));
    }

    return ret;
}
