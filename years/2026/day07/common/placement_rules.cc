#include "placement_rules.hpp"

#include <fmt/ranges.h>
#include <regex>
#include <stdexcept>
#include <string>
#include <vector>

std::vector<PlacementRule> ParseRules(std::istream& input)
{
    std::vector<PlacementRule> ret;

    // ABC is at 10606,13707
    const std::regex absoluteRegex(R"((\w+) is at (-?\d+),(-?\d+))");

    // BCD is +17,-161 from ABC
    // BCD is -17,+161 from ABC
    const std::regex relativeRegex(R"((\w+) is ([+-]?\d+),([+-]?\d+) from (\w+))");

    // SHOVEL is between FGH and CDE
    // XYZ is between FGH and CDE
    const std::regex betweenRegex(R"((\w+) is between (\w+) and (\w+))");

    std::string line;

    while (std::getline(input, line))
    {
        // Remove a carriage return character ('\r') from the end of line if it exists
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }

        std::smatch match;

        if (std::regex_match(line, match, absoluteRegex))
        {
            AbsolutePointRule op {match[1].str(), std::stoi(match[2]), std::stoi(match[3])};
            ret.push_back(op);
            // fmt::println("{}", op);
        }
        else if (std::regex_match(line, match, relativeRegex))
        {
            RelativePointRule op {match[1].str(), match[4].str(), std::stoi(match[2]), std::stoi(match[3])};
            ret.push_back(op);
            // fmt::println("{}", op);
        }
        else if (std::regex_match(line, match, betweenRegex))
        {
            MidPointRule op {match[1].str(), match[2].str(), match[3].str()};
            ret.push_back(op);
            // fmt::println("{}", op);
        }
    }

    if (input.bad())
    {
        throw std::runtime_error("An I/O error occurred while reading the file.");
    }

    return ret;
}
