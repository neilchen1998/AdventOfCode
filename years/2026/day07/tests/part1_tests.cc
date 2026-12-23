#include <catch2/catch_test_macros.hpp>
#include <fstream>

#include "grid_geometry.hpp"
#include "solution.hpp"

TEST_CASE("Day 07 Part 1", "[day07][part1]")
{
    std::ifstream input {AOC_EXAMPLE_FILE};
    REQUIRE(input.is_open());
    REQUIRE(SolvePartOne(input) == (Point {10185, 13797}));
}
