#include "ingredient.hpp"

#include <algorithm>
#include <cstddef>
#include <fmt/core.h>
#include <fmt/ranges.h>
#include <iostream>
#include <istream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

bool CanMergeInclusive(const Interval& cur, const Interval& next)
{
    // (10, 20) and (12, 50)
    // this can be merged
    if (next.first <= cur.second)
    {
        return true;
    }

    // (10, 20) and (21, 50) can be merged
    // But (10, 20) and (22, 50) can not be merged
    if (cur.second < std::numeric_limits<long long>::max())
    {
        return next.first <= cur.second + 1;
    }

    return false;
}

std::vector<Interval> MergeInclusiveIntervals(std::vector<Interval> intervals)
{
    for (auto& [start, end] : intervals)
    {
        if (end < start)
        {
            std::swap(start, end);
        }
    }

    // Sort the ranges from small to large
    std::ranges::sort(intervals, [](const Interval& a, const Interval& b) {
        if (a.first != b.first)
        {
            return a.first < b.first;
        }

        return a.second < b.second;
    });

    std::vector<Interval> ret;
    ret.reserve(intervals.size());
    ret.push_back(intervals.front());

    for (size_t i = 1; i < intervals.size(); ++i)
    {
        auto& cur = ret.back();
        auto& next = intervals[i];

        // Check if we can merge the two ranges together
        // if so, then we grab the largest second value between the two
        // if not, then we just push back the next one
        if (CanMergeInclusive(cur, next))
        {
            cur.second = std::max(cur.second, next.second);
        }
        else
        {
            ret.push_back(next);
        }
    }

    return ret;
}

Ingredients ReadIngredients(std::istream& input)
{
    bool queryPart = false;
    std::string line;
    std::vector<Interval> ranges;
    std::vector<uint64_t> queries;
    while (std::getline(input, line))
    {
        if (line.empty())
        {
            queryPart = true;
        }

        if (!queryPart)
        {
            std::istringstream iss(line);
            long long start, end;
            char dash;

            if (iss >> start >> dash >> end && dash == '-')
            {
                ranges.emplace_back(start, end);
            }
        }
        else
        {
            std::istringstream iss(line);
            long long query;
            if (iss >> query)
            {
                queries.emplace_back(query);
            }
        }
    }

    return {MergeInclusiveIntervals(std::move(ranges)), std::move(queries)};
}
