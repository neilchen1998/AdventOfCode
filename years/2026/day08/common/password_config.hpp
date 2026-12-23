#pragma once

#include <cstddef>
#include <cstdint>
#include <istream>
#include <string>

struct PasswordInfo
{
    std::string seed;
    size_t start = 0;
    size_t length = 0;
};
PasswordInfo ParseInput(std::istream& input);
