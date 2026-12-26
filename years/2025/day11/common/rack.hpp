#pragma once

#include <cstdint>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>

using Racks = std::unordered_map<std::string, std::vector<std::string>>;

Racks ParseRacks(std::istream& input);
