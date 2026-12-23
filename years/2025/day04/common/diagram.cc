#include "diagram.hpp"

#include <istream>
#include <string>

Diagram LoadDiagram(std::istream& input)
{
    Diagram map;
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
