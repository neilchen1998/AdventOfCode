#include "network_graph.hpp"

#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

std::unordered_map<size_t, std::vector<size_t>> GenerateMap(std::istream& input)
{
    std::unordered_map<size_t, std::vector<size_t>> ret;

    std::string line;
    while (std::getline(input, line))
    {
        int key, value;
        char dash = '-', comma = ',';

        std::stringstream ss(line);

        if (!(ss >> key >> dash))
        {
            continue;
        }

        while (ss >> value)
        {
            ret[key].push_back(value);

            // Check if there is a comma at the end
            // if not then we break
            if (!(ss >> comma))
            {
                break;
            }
        }
    }

    if (!input.eof())
    {
        throw std::runtime_error("Invalid input format");
    }

    return ret;
}

std::unordered_map<size_t, std::unordered_set<size_t>> GenerateAdjacenyGraph(const std::unordered_map<size_t, std::vector<size_t>>& map)
{
    std::unordered_map<size_t, std::unordered_set<size_t>> graph;
    for (const auto& [u, neighbours] : map)
    {
        for (size_t v : neighbours)
        {
            graph[u].insert(v);
            graph[v].insert(u);
        }
    }

    return graph;
}
