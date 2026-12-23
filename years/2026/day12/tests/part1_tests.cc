#include <catch2/catch_test_macros.hpp>
#include <fstream>

#include "solution.hpp"

TEST_CASE("Day 12 Part 1", "[day12][part1]")
{
    std::ifstream input {AOC_EXAMPLE_FILE};
    REQUIRE(input.is_open());
    REQUIRE(SolvePartOne(input) == 19472200);
}
