#include "password_config.hpp"

#include <regex>
#include <stdexcept>
#include <string>

PasswordInfo ParseInput(std::istream& input)
{
    PasswordInfo ret {};

    // Seed: bvkfpthd
    const std::regex seedRegex(R"(Seed: (\w+))");

    // Password start: 1392
    const std::regex startRegex(R"(Password start: (\d+))");

    // Password length: 16
    const std::regex lengthRegex(R"(Password length: (\d+))");

    std::string line;
    while (std::getline(input, line))
    {
        // Remove a carriage return character ('\r') from the end of line if it exists
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }

        std::smatch match;

        if (std::regex_match(line, match, seedRegex))
        {
            ret.seed = match[1].str();
        }
        else if (std::regex_match(line, match, startRegex))
        {
            ret.start = std::stoi(match[1]);
        }
        else if (std::regex_match(line, match, lengthRegex))
        {
            ret.length = std::stoi(match[1]);
        }
    }

    if (input.bad())
    {
        throw std::runtime_error("An I/O error occurred while reading the file.");
    }

    return ret;
}
