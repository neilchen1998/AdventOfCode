#pragma once

#include <fstream>
#include <vector>

using Diagram = std::vector<std::vector<char>>;

// constexpr std::array<int, 8> dr {1,  1,  0, -1, -1, -1, 0, 1};
// constexpr std::array<int, 8> dc {0, -1, -1, -1,  0,  1, 1, 1};

std::vector<std::vector<char>> LoadDiagram(std::istream& input);
