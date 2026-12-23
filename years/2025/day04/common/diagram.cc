#include "diagram.hpp"

#include <istream>
#include <string>

std::vector<std::vector<char>> LoadDiagram(std::istream& input)
{
    std::vector<std::vector<char>> map;
    std::string line;
    while (std::getline(input, line))
    {
        std::vector<char> row;
        for (const char c : line)
        {
            row.push_back(c);
        }
        map.push_back(row);
    }

    return map;
}
