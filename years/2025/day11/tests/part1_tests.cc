#include <catch2/catch_test_macros.hpp>
#include <fstream>

#include "solution.hpp"

TEST_CASE("2025 Day 11 Part 1", "[2025][day11][part1]")
{
    std::ifstream input {AOC_EXAMPLE_FILE_1};
    REQUIRE(input.is_open());
    REQUIRE(SolvePartOne(input) == 5);
}
