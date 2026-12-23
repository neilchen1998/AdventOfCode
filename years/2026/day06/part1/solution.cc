#include "solution.hpp"

#include <algorithm>
#include <fmt/ranges.h>
#include <queue>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

/// Calculates the eccentricity of a vertex in a given graph (unweighted).
///
/// This function uses BFS with an std::queue that travels from start to the entire graph.
/// It uses an std::unordered_map to keep track of the distances (which also tracks if we have visited a vertex or not).
///
/// @param graph An adjacency map that represents the graph.
/// @param start The vertex from which distances are measured.
/// @return The largest shortest-path distance from start vertex.
uint32_t CalculateEccentricity(const std::unordered_map<size_t, std::unordered_set<size_t>>& graph, size_t start)
{
    uint32_t eccentricity = 0;
    std::unordered_map<size_t, uint32_t> distances;
    distances[start] = 0;

    std::queue<size_t> q;
    q.push(start);

    while (!q.empty())
    {
        size_t u = q.front();
        q.pop();

        if (auto it = graph.find(u); it != graph.end())
        {
            for (const auto& v : it->second)
            {
                if (distances.find(v) == distances.end())
                {
                    distances[v] = distances[u] + 1;
                    eccentricity = std::max(distances[v], eccentricity);
                    q.push(v);
                }
            }
        }
    }

    return eccentricity;
}
std::size_t SolvePartOne(std::istream& input)
{
    std::unordered_map<size_t, std::vector<size_t>> map = GenerateMap(input);

    // for (const auto& [key, values] : map)
    // {
    //     fmt::println("Key: {}, value(s): {}", key, values);
    // }

    // Make the graph undirected
    std::unordered_map<size_t, std::unordered_set<size_t>> graph = GenerateAdjacenyGraph(map);

    // Find the eccentricity value for each node
    std::unordered_map<size_t, uint32_t> eccentricities;
    for (const auto& [u, _] : graph)
    {
        eccentricities[u] = CalculateEccentricity(graph, u);
    }

    // A lambda that sorts based on the value inside the key-value pair
    // If there is a tie, then use the key to break the tie
    auto cmp = [](const auto& a, const auto& b) { return std::tie(a.second, a.first) < std::tie(b.second, b.first); };

    // std::vector<std::pair<size_t, uint32_t>> sortedEccentricities(eccentricities.begin(), eccentricities.end());
    // std::partial_sort(sortedEccentricities.begin(), sortedEccentricities.begin() + 5, sortedEccentricities.end(), cmp);

    // Find the element such that it has the lowest eccentricity value
    auto minIt = std::min_element(eccentricities.begin(), eccentricities.end(), cmp);

    return minIt->first;
}
