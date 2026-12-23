#pragma once

#include <cstddef>
#include <vector>

using Interval = std::pair<uint64_t, uint64_t>;

struct Ingredients
{
    std::vector<Interval> ranges;
    std::vector<uint64_t> queries;
};

bool CanMergeInclusive(const Interval& cur, const Interval& next);

std::vector<Interval> MergeInclusiveIntervals(std::vector<Interval> intervals);

Ingredients ReadIngredients(std::istream& input);
