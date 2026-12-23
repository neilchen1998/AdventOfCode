#pragma once

#include <cstdint>
#include <functional>
#include <istream>
#include <vector>

using Operation = std::function<uint64_t(uint64_t)>;
std::vector<Operation> GetOps(std::istream& input);
