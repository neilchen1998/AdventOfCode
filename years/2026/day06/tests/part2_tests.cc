#include <catch2/catch_test_macros.hpp>
#include <fstream>

#include "solution.hpp"

TEST_CASE("Day 06 Part 2", "[day06][part2]")
{
    std::ifstream input {AOC_EXAMPLE_FILE};
    REQUIRE(input.is_open());
    const std::array<Point, 3> testKnowns {{{11, 20}, {10, 22}, {12, 20}}};
    REQUIRE(SolvePartTwo(input, testKnowns, 7) == (Point {12, 22}));
}
