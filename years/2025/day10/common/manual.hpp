#pragma once

#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

struct Manual
{
    std::vector<uint16_t> lights;
    std::vector<std::vector<uint16_t>> groups;
    std::vector<uint16_t> values;
};

std::vector<Manual> ParseManual(std::istream& input);

std::optional<int64_t> SolveManual(const Manual& manual, bool solveJoltage);
