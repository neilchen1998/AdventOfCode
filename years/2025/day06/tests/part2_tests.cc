#include <catch2/catch_test_macros.hpp>
#include <fstream>

#include "solution.hpp"

TEST_CASE("2025 Day 06 Part 2", "[2025][day06][part2]")
{
    std::ifstream input {AOC_EXAMPLE_FILE};
    REQUIRE(input.is_open());
    REQUIRE(SolvePartTwo(input) == 3263827);
}
