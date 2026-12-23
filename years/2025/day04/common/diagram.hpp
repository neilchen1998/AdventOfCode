#pragma once

#include <fstream>
#include <vector>

using Diagram = std::vector<std::vector<char>>;

Diagram LoadDiagram(std::istream& input);
