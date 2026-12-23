#include "digit_operations.hpp"

#include <fmt/ranges.h>
#include <stdexcept>
#include <string>
#include <vector>

auto bskpFunc = [](std::uint64_t input) -> uint64_t { return input / 10; };

auto octFunc = [](std::uint64_t input) -> uint64_t {
    uint64_t ret = 0;
    uint64_t multiplicands = 1;

    if (input == 0)
    {
        return 0;
    }

    while (input > 0)
    {
        ret += (input % 8) * multiplicands;
        input /= 8;
        multiplicands *= 10;
    }

    return ret;
};

auto multiplicationFunc = [](std::uint64_t input, uint64_t multiplicand) -> uint64_t { return input * multiplicand; };

auto divisionFunc = [](std::uint64_t input, uint64_t divisor) -> uint64_t {
    if (divisor == 0)
    {
        throw std::runtime_error("Division by zero");
    }

    return input / divisor;
};

auto subFunc = [](std::uint64_t input, uint64_t before, uint64_t after) -> uint64_t {
    std::string str = std::to_string(input);

    for (char& c : str)
    {
        if (c == before + '0')
        {
            c = after + '0';
        }
    }

    return std::stoull(str);
};

auto addDigitFunc = [](std::uint64_t input, uint64_t digit) -> uint64_t { return input * 10 + digit; };

std::vector<Operation> GetOps(std::istream& input)
{
    // All available operations
    std::vector<Operation> operations;

    // Special operations
    bool bksp = false;
    bool oct = false;

    std::string command;
    while (input >> command)
    {
        command = command.substr(1, command.size() - 2);

        // fmt::println("Command: {}", command);

        // We store the operation functions based on the inputs
        // Since each operation has its own unique signature, e.g., some have additional arguments,
        // we need to use a lambda to wrap them
        if (!bksp && command == "bksp")
        {
            operations.push_back(bskpFunc);
            bksp = true;
        }
        else if (!oct && command == "oct")
        {
            operations.push_back(octFunc);
            oct = true;
        }
        else if (command.front() == '*')
        {
            uint64_t multiplicand = std::stoull(command.substr(1, command.size()));
            operations.push_back([=](uint64_t input) { return multiplicationFunc(input, multiplicand); });
        }
        else if (command.front() == '/')
        {
            uint64_t divisor = std::stoull(command.substr(1, command.size()));
            operations.push_back([=](uint64_t input) { return divisionFunc(input, divisor); });
        }
        else if (size_t pos = command.find("->"); pos != std::string::npos)
        {
            uint64_t before = std::stoull(command.substr(0, pos));
            uint64_t after = std::stoull(command.substr(pos + 2));

            // fmt::println("Before: {}, after: {}", before, after);

            operations.push_back([=](uint64_t input) { return subFunc(input, before, after); });
        }
        else
        {
            uint64_t num = std::stoull(command);

            operations.push_back([=](uint64_t input) { return addDigitFunc(input, num); });
        }
    }

    if (!input.eof())
    {
        throw std::runtime_error("Invalid input format");
    }

    return operations;
}
