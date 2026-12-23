#include "solution.hpp"

#include <cassert>
#include <fmt/ranges.h>
#include <optional>
#include <queue>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

struct RuleState
{
    const PlacementRule* rule = nullptr;
    size_t unresolvedUpstreamCnt = 0;
    bool visited = false;
};

struct PointNode
{
    ///@brief The IDs of ruleStates that define this node
    std::vector<size_t> ruleStates;

    ///@brief The IDs of nodes that are dependent on this node
    std::vector<size_t> downstreams;

    ///@brief An optional member of Point if solved
    std::optional<Point> pt = std::nullopt;
};

Point SolvePartOne(std::istream& input)
{
    const std::string TARGET {"SHOVEL"};
    std::vector<PlacementRule> rules = ParseRules(input);

    // We need to use fmt::join since we are using std::views::take() to slice up std::vector<PlacementRule>

    // Process all the rules to generate a graph and a vector of RuleStates
    std::unordered_map<std::string, PointNode> graph;
    std::vector<RuleState> ruleStates;

    for (const auto& rule : rules)
    {
        // clang-format off
        std::visit([&](const auto& arg)
        {
            // Insert the node name to the graph
            auto [it, _] = graph.try_emplace(arg.node);

            const size_t idx = ruleStates.size();
            it->second.ruleStates.push_back(idx);
            ruleStates.emplace_back(&rule);
        }, rule);
        // clang-format on
    }

    // Gather all upstream nodes that can help us find the target
    std::unordered_set<std::string> upstreamNodes;
    std::queue<std::string> q;
    q.push(TARGET);
    while (!q.empty())
    {
        std::string cur = std::move(q.front());
        q.pop();

        if (auto p = upstreamNodes.insert(cur); p.second != true)
        {
            continue;
        }

        // Make sure the node is present in the graph
        const auto it = graph.find(cur);
        if (it == graph.end())
        {
            throw std::runtime_error("Undefined location: " + cur);
        }

        // Process all the ruleStates that this node carries
        // add the nodes that mentions the current node to the queue
        for (const size_t idx : it->second.ruleStates)
        {
            // clang-format off
            std::visit(
            [&](auto&& instr)
            {
                using T = std::decay_t<decltype(instr)>;

                // We only care about RelativePointRule & MidPointRule
                // since AbsolutePointRule is trivial
                if constexpr (std::is_same_v<T, RelativePointRule>)
                {
                    q.push(instr.ref);
                }
                else if constexpr (std::is_same_v<T, MidPointRule>)
                {
                    q.push(instr.ref1);
                    q.push(instr.ref2);
                }
            }, *ruleStates[idx].rule);
            // clang-format on
        }
    }

    // Build the relationship map from all the upstream nodes
    for (const std::string& node : upstreamNodes)
    {
        for (const size_t idx : graph.at(node).ruleStates)
        {
            auto add_dependency = [&](const std::string& dep) mutable {
                ++ruleStates[idx].unresolvedUpstreamCnt;

                graph.at(dep).downstreams.push_back(idx);
            };

            // clang-format off
            std::visit(
            [&](auto&& instr)
            {
                using T = std::decay_t<decltype(instr)>;

                // We only care about RelativePointRule & MidPointRule
                // since AbsolutePointRule is trivial
                if constexpr (std::is_same_v<T, RelativePointRule>)
                {
                    add_dependency(instr.ref);
                }
                else if constexpr (std::is_same_v<T, MidPointRule>)
                {
                    add_dependency(instr.ref1);
                    add_dependency(instr.ref2);
                }
            }, *ruleStates[idx].rule);
            // clang-format on
        }
    }

    // Topological sort (Kahn's algorithm)
    // Use a queue to store the IDs of nodes to visit
    // Explore nodes without no resolved upstream nodes
    std::queue<size_t> qReadyToExplore;
    for (const std::string& node : upstreamNodes)
    {
        for (const size_t idx : graph.at(node).ruleStates)
        {
            if (ruleStates[idx].unresolvedUpstreamCnt == 0)
            {
                qReadyToExplore.push(idx);
            }
        }
    }

    while (!qReadyToExplore.empty())
    {
        const size_t descriptionIdx = qReadyToExplore.front();
        qReadyToExplore.pop();

        RuleState* curDescriptionPtr = &ruleStates[descriptionIdx];

        if (curDescriptionPtr->visited)
        {
            continue;
        }

        curDescriptionPtr->visited = true;

        // clang-format off
        const Point result = std::visit([&](const auto& instr) -> Point
        {
            using T = std::decay_t<decltype(instr)>;

            if constexpr (std::is_same_v<T, AbsolutePointRule>)
            {
                return { instr.x, instr.y };
            }
            else if constexpr (std::is_same_v<T, RelativePointRule>)
            {
                const Point& ref = *graph.at(instr.ref).pt;

                return {ref.x + instr.dx, ref.y + instr.dy};
            }
            else if constexpr (std::is_same_v<T, MidPointRule>)
            {
                const Point& ref1 = *graph.at(instr.ref1).pt;
                const Point& ref2 = *graph.at(instr.ref2).pt;

                return {static_cast<int32_t>(0.5 * (ref1.x + ref2.x)), static_cast<int32_t>(0.5 * (ref1.y + ref2.y))};
            }
            else
            {
                static_assert(std::is_same_v<T, void>, "Unhandled rule type");
            }
        }, *curDescriptionPtr->rule);
        // clang-format on

        // Find the destination node of what this rule takes us to
        const std::string& destinationNodeName =
            std::visit([](const auto& target) -> const std::string& { return target.node; }, *curDescriptionPtr->rule);

        // Check if the node from the graph has been solved already
        // if not, then update it
        // if so, then check if the current rule yields the same result as the previous one does
        PointNode& node = graph.at(destinationNodeName);
        if (!node.pt)
        {
            node.pt = result;
        }
        else if (*node.pt != result)
        {
            throw std::runtime_error(fmt::format("Conflicting coordinates for {}: {} vs {}", destinationNodeName, *node.pt, result));
        }

        // Loop through all the downstream nodes of the destination node
        for (const size_t downstreamIdx : node.downstreams)
        {
            --ruleStates[downstreamIdx].unresolvedUpstreamCnt;

            // Only add to the queue for exploration when there is no unresolved nodes anymore
            if (ruleStates[downstreamIdx].unresolvedUpstreamCnt == 0)
            {
                qReadyToExplore.push(downstreamIdx);
            }
        }
    }

    const auto& result = graph.at(TARGET).pt;

    if (!result)
    {
        throw std::runtime_error("SHOVEL could not be calculated");
    }

    return *result;
}
