#pragma once

#include <cstddef>
#include <cstdint>
#include <fmt/ranges.h>
#include <istream>
#include <optional>
#include <string>
#include <variant>
#include <vector>

#include "grid_geometry.hpp"

struct AbsolutePointRule
{
    std::string node;
    int32_t x;
    int32_t y;
};

struct RelativePointRule
{
    std::string node;
    std::string ref;
    int32_t dx;
    int32_t dy;
};

struct MidPointRule
{
    std::string node;
    std::string ref1;
    std::string ref2;
};

using PlacementRule = std::variant<AbsolutePointRule, RelativePointRule, MidPointRule>;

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

std::vector<PlacementRule> ParseRules(std::istream& input);
