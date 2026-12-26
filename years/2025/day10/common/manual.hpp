#pragma once

#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

struct Manual
{
    std::vector<int16_t> lights;
    std::vector<std::vector<int16_t>> groups;
    std::vector<int16_t> values;
};

std::vector<Manual> ParseManual(std::istream& input);

std::optional<int64_t> SolveManual(const Manual& manual, bool solveJoltage);
